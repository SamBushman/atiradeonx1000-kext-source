#!/usr/bin/env python3
"""proof_guard_triage.py - classify the stock blocks that no run has reached (AGREE rows with 1..5 uncovered blocks).

For each uncovered block B of a stock function: build the CFG (proof_cov.cfg), find the conditional branches that decide B (walking up
through straight-line / unconditional predecessors, depth <= 4), render each as `lhs OP rhs` by tracing the compared registers back through the
instruction stream (mr/li/addi/lwz/call results; a register that reaches the function entry untouched is an argument `argN` = rN+2 numbering:
r3 -> arg0).  Classes:
  a  the guard compares an argument / a field of an argument / a global word with a constant or another such value: nameable input or memory state
  b  the guard compares the result of a call (allocator, status, parser) or the block is an error exit: needs a fault or a callee result we inject
  c  the block holds no live code (only nops / traps) or its guard is a constant contradiction
  d  unclear (a phi, an unmodelled instruction, an indirect branch)
Heuristic first pass: a human must read every `a` line before it becomes a spec (the tool prints the guard chain it used).
usage: proof_guard_triage.py --stock STOCK --extent extent_all.tsv --ledger PROOF_LEDGER.tsv --coverage cov1.tsv,cov2.tsv,.. --out OUT.tsv [--max-unc 5]
"""
import argparse, collections, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil
from proof_cov import cfg, switch_targets
from proof_static import decode_branch


def sx(v, b): return v - (1 << b) if v & (1 << (b - 1)) else v


def load_func(img, ad, sz):
    raw = img.read(ad, sz)
    ws = struct.unpack('>%dI' % (len(raw) // 4), raw[:len(raw) - len(raw) % 4])
    ws = list(ws)
    while ws and ws[-1] == 0x60000000: ws.pop()
    return ws


class Fn:
    def __init__(self, start, ws):
        self.start, self.ws = start, ws
        self.end = start + 4 * len(ws)
        leaders, self.flags, self.seen = cfg(ws, start, want_seen=True)
        self.leaders = leaders
        self.blk_end = {}
        for i, l in enumerate(leaders):
            self.blk_end[l] = leaders[i + 1] if i + 1 < len(leaders) else self.end
        self.succ = collections.defaultdict(list); self.pred = collections.defaultdict(list)
        for l in leaders:
            last = self.blk_end[l] - 4
            w = self.W(last); op = w >> 26; nxt = self.blk_end[l]
            ss = []
            if op == 18 and not (w & 1): ss = [decode_branch(w, last)[1]]
            elif op == 16 and not (w & 1):
                t = decode_branch(w, last)[1]; bo = (w >> 21) & 31
                ss = [t] if bo & 20 == 20 else [t, nxt]
            elif op == 19 and ((w >> 1) & 0x3ff) == 16 and not (w & 1) and ((w >> 21) & 31) & 20 == 20: ss = []           # blr
            elif op == 19 and ((w >> 1) & 0x3ff) == 528 and not (w & 1):
                sw = switch_targets(ws, start, last); ss = sorted(set(sw)) if sw else []
            else: ss = [nxt] if nxt < self.end else []
            for s in ss:
                if s in self.blk_end:
                    self.succ[l].append(s); self.pred[s].append(l)

    def W(self, a): return self.ws[(a - self.start) // 4]

    def block_of(self, a):
        b = None
        for l in self.leaders:
            if l <= a: b = l
        return b


# ---- mini decoder -------------------------------------------------------------------------------------------------------------------------
def dec(w):
    op = w >> 26; rd = (w >> 21) & 31; ra = (w >> 16) & 31; rb = (w >> 11) & 31; imm = sx(w & 0xffff, 16); uimm = w & 0xffff
    xo = (w >> 1) & 0x3ff
    if op == 14: return ('li', rd, imm) if ra == 0 else ('addi', rd, ra, imm)
    if op == 15: return ('lis', rd, imm) if ra == 0 else ('addis', rd, ra, imm)
    if op == 24: return ('ori', ra, rd, uimm)           # ori ra,rs,uimm  (rs=rd field)
    if op in (32, 34, 40, 42): return ('ld', rd, ra, imm, {32: 4, 34: 1, 40: 2, 42: 2}[op])
    if op == 31 and xo == 444: return ('mr', ra, rd) if rd == rb else ('or', ra, rd, rb)
    if op in (11, 10): return ('cmpi', (w >> 23) & 7, ra, imm if op == 11 else uimm, op == 10)
    if op == 31 and xo in (0, 32): return ('cmp', (w >> 23) & 7, ra, rb, xo == 32)
    if op == 31 and xo == 266: return ('add', rd, ra, rb)
    if op == 31 and xo == 339 and ((w >> 11) & 0x3ff) == 0x100: return ('mflr', rd)
    if op == 21: return ('xf', ra, rd, 'rlwinm')
    if op in (28, 29): return ('xf', ra, rd, 'andi')
    if op == 31 and xo in (922, 954, 26, 536, 824, 792, 24, 28): return ('xf', ra, rd, 'xf')
    if op == 31 and xo in (40, 235, 75, 11, 10, 8, 104, 136, 200, 234): return ('bin', rd, ra, rb)   # subf mullw mulhw mulhwu .. neg
    if op == 31 and xo in (23, 87, 279, 343, 311, 55, 119, 375): return ('ldx', rd, ra, rb)
    if op == 31 and xo in (28, 60, 316, 284, 476, 412): return ('bin', ra, rd, rb)                 # and andc xor eqv nand orc
    if op in (8, 12, 13): return ('addic', rd, ra, imm)
    if op == 7: return ('bin', rd, ra, ra)
    if op == 18 and (w & 1): return ('call', decode_branch(w, 0)[1])
    return ('?', w)


CALLER_SAVED = set(range(3, 13))


def reg_name(r): return 'r%d' % r


def trace(fn, reg, blk, idx_end, depth=0, seen=None):
    """expression for register `reg` just before instruction index idx_end (address) in block blk; walks back through unique predecessors"""
    if depth > 14: return ('unk', 'depth')
    seen = seen or set()
    a = idx_end - 4
    while a >= blk:
        w = fn.W(a); d = dec(w)
        if d[0] == 'call':
            if reg in CALLER_SAVED:
                return ('ret', '%x' % ((a + 0) if False else (decode_branch(w, a)[1])), reg == 3)
        elif d[0] in ('li',) and d[1] == reg: return ('const', d[2])
        elif d[0] == 'lis' and d[1] == reg: return ('const', (d[2] << 16) & 0xffffffff)
        elif d[0] == 'addi' and d[1] == reg:
            e = trace(fn, d[2], blk, a, depth + 1, seen); return add_c(e, d[3])
        elif d[0] == 'addis' and d[1] == reg:
            e = trace(fn, d[2], blk, a, depth + 1, seen); return add_c(e, (d[3] << 16))
        elif d[0] == 'ori' and d[1] == reg:
            e = trace(fn, d[2], blk, a, depth + 1, seen)
            return ('const', (e[1] | d[3]) & 0xffffffff) if e[0] == 'const' else ('unk', 'ori')
        elif d[0] == 'mr' and d[1] == reg: return trace(fn, d[2], blk, a, depth + 1, seen)
        elif d[0] == 'ld' and d[1] == reg:
            e = trace(fn, d[2], blk, a, depth + 1, seen)
            return ('mem', e, d[3], d[4])
        elif d[0] == 'mflr' and d[1] == reg: return ('glob',)
        elif d[0] == 'xf' and d[1] == reg: return ('xf', trace(fn, d[2], blk, a, depth + 1, seen))
        elif d[0] == 'addic' and d[1] == reg: return add_c(trace(fn, d[2], blk, a, depth + 1, seen), d[3])
        elif d[0] in ('add', 'bin', 'ldx') and d[1] == reg:
            return ('bin', trace(fn, d[2], blk, a, depth + 1, seen), trace(fn, d[3], blk, a, depth + 1, seen))
        elif d[0] == '?':
            # unmodelled instruction: does it write reg? (conservative: rD field of arithmetic forms)
            op = w >> 26
            if op in (31, 21, 20, 23, 28, 29, 25, 26, 27, 30, 12, 13, 7, 8) and (((w >> 21) & 31) == reg or ((w >> 16) & 31) == reg and op in (21, 28, 29, 24, 25, 26, 27, 20, 23)):
                return ('unk', 'insn %08x' % w)
        a -= 4
    # block start
    if blk == fn.start:
        if 3 <= reg <= 10: return ('arg', reg - 3)
        if reg == 1: return ('sp',)
        return ('unk', 'entry r%d' % reg)
    ps = fn.pred.get(blk, [])
    if len(ps) == 1:
        p = ps[0]
        return trace(fn, reg, p, fn.blk_end[p], depth + 1, seen)
    if len(ps) == 0: return ('unk', 'no pred')
    if blk in seen: return ('unk', 'loop')
    seen = seen | {blk}
    exprs = [trace(fn, reg, p, fn.blk_end[p], depth + 1, seen) for p in ps]
    if all(e == exprs[0] for e in exprs): return exprs[0]
    return ('phi', len(ps))


def add_c(e, c):
    if e[0] == 'const': return ('const', (e[1] + c) & 0xffffffff)
    if c == 0: return e
    return ('plus', e, c)


def show(e):
    k = e[0]
    if k == 'const': return '0x%x' % e[1] if e[1] > 9 else str(e[1])
    if k == 'arg': return 'arg%d' % e[1]
    if k == 'mem':
        base = show(e[1]); off = e[2]
        return '*%d(%s%+d)' % (e[3], base, off) if off else '*%d(%s)' % (e[3], base)
    if k == 'plus': return '(%s%+d)' % (show(e[1]), e[2])
    if k == 'xf': return 'f(%s)' % show(e[1])
    if k == 'bin': return '(%s op %s)' % (show(e[1]), show(e[2]))
    if k == 'ret': return 'ret(sub_%s)' % e[1]
    if k == 'phi': return 'phi%d' % e[1]
    if k == 'sp': return 'sp'
    if k == 'glob': return 'IMG'
    return 'unk(%s)' % (e[1] if len(e) > 1 else '?')


def kinds(e):
    k = e[0]
    if k == 'arg': return {'arg'}
    if k == 'const': return {'const'}
    if k == 'mem' or k == 'plus' or k == 'xf': return kinds(e[1]) | ({'mem'} if k == 'mem' else set())
    if k == 'bin': return kinds(e[1]) | kinds(e[2])
    if k == 'ret': return {'ret'}
    if k == 'sp': return {'sp'}
    if k == 'glob': return {'glob'}
    return {'unk'}


def guard_of(fn, pblk, B, taken):
    """render the conditional branch ending pblk that leads to B; returns (text, lhs_kinds, rhs_kinds)"""
    last = fn.blk_end[pblk] - 4; w = fn.W(last); op = w >> 26
    if op == 19 and ((w >> 1) & 0x3ff) == 528:   # switch
        # index compare precedes
        blk = pblk; hops = 0
        while hops < 6:
            for a in range((last if blk == pblk else fn.blk_end[blk]) - 4, blk - 1, -4):
                d = dec(fn.W(a))
                if d[0] == 'cmpi':
                    e = trace(fn, d[2], blk, a); return ('switch(%s) case-dispatch' % show(e), kinds(e), {'const'})
            ps = fn.pred.get(blk, [])
            if len(ps) != 1: break
            blk = ps[0]; hops += 1
        return ('switch(?)', {'unk'}, {'unk'})
    bo = (w >> 21) & 31; bi = (w >> 16) & 31; crf = bi >> 2; bit = bi & 3
    if bo & 4 == 0 and bo & 20 != 20 and False: pass
    if bo & 20 == 20: return ('uncond', set(), set())
    if bo & 4 == 0:   # decrement ctr forms: not modelled
        return ('ctr-loop', {'unk'}, {'unk'})
    truebit = bool(bo & 8)       # branch if bit is set
    cond_true = (taken == truebit)   # the CR bit value that leads to B
    # find compare for this CR field
    cmpd = None; cmpa = None; blk = pblk; hops = 0
    while cmpd is None and hops < 6:
        a = fn.blk_end[blk] - 4 if blk != pblk else last - 4
        while a >= blk:
            d = dec(fn.W(a))
            if d[0] in ('cmpi', 'cmp') and d[1] == crf: cmpd = d; cmpa = a; break
            if crf == 0:
                w2 = fn.W(a); o2 = w2 >> 26; x2 = (w2 >> 1) & 0x3ff
                if o2 in (28, 29) or (w2 & 1 and o2 == 21) or (w2 & 1 and o2 == 31 and x2 not in (467, 144, 19, 339, 371, 598, 659, 20, 150)):
                    dest = ((w2 >> 16) & 31) if (o2 in (28, 29, 21) or x2 in (444, 28, 316, 60, 284, 476, 412, 824, 792, 26, 922, 954, 536, 24, 27, 794, 982)) else ((w2 >> 21) & 31)
                    cmpd = ('cmpi', 0, dest, 0, False); cmpa = a + 4; break
            a -= 4
        if cmpd: break
        ps = fn.pred.get(blk, [])
        if len(ps) != 1: break
        blk = ps[0]; hops += 1
    if cmpd is None: return ('cr%d bit%d == %d (compare in a predecessor)' % (crf, bit, cond_true), {'unk'}, {'unk'})
    l = trace(fn, cmpd[2], blk, cmpa)
    if cmpd[0] == 'cmpi': r = ('const', cmpd[3] & 0xffffffff)
    else: r = trace(fn, cmpd[3], blk, cmpa)
    unsigned = cmpd[4]
    name = [['<', '>=%s' % '', ], ['>', '<='], ['==', '!='], ['unordered', 'ordered']][bit]
    opstr = name[0] if cond_true else {'<': '>=', '>': '<=', '==': '!=', 'unordered': 'ordered'}[name[0]]
    return ('%s %s%s %s' % (show(l), opstr, 'u' if unsigned else '', show(r)), kinds(l), kinds(r))


def triage_block(fn, B):
    """-> (class, condition text, chain)"""
    # dead code check
    words = [fn.W(a) for a in range(B, fn.blk_end[B], 4)]
    if all(w in (0x60000000, 0) for w in words): return ('c', 'block holds only nops/zero words', '')
    if any((w >> 26) == 31 and ((w >> 1) & 0x3ff) == 4 and ((w >> 21) & 31) == 31 for w in words[:2]): return ('c', 'unconditional trap (tw 31)', '')
    chain = []; conds = []
    frontier = [(B, 0)]; seenb = set()
    while frontier:
        blk, dep = frontier.pop(0)
        if blk in seenb or dep > 14: continue
        seenb.add(blk)
        for p in fn.pred.get(blk, []):
            last = fn.blk_end[p] - 4; w = fn.W(last); op = w >> 26
            if op == 16 and not (w & 1) and not (((w >> 21) & 31) & 20 == 20):
                t = decode_branch(w, last)[1]
                taken = (t == blk)
                g = guard_of(fn, p, blk, taken)
                conds.append((p, g)); chain.append('%x:%s' % (p, g[0]))
                if len(conds) >= 4: frontier = []
            elif op == 19 and ((w >> 1) & 0x3ff) == 16 and not (w & 1) and not (((w >> 21) & 31) & 20 == 20):
                g = guard_of(fn, p, blk, False)      # conditional return (beqlr/bnelr...): B is the not-returning fallthrough
                conds.append((p, g)); chain.append('%x:%s' % (p, g[0]))
                if len(conds) >= 4: frontier = []
            elif op == 19 and ((w >> 1) & 0x3ff) == 528 and not (w & 1):
                g = guard_of(fn, p, blk, True); conds.append((p, g)); chain.append('%x:%s' % (p, g[0]))
            else:
                frontier.append((p, dep + 1))
    if not conds: return ('d', 'no conditional guard found (entry fallthrough or loop)', '')
    # prefer the first (nearest) guard
    p, (txt, lk, rk) = conds[0]
    allk = lk | rk
    ret_err = False
    if 'ret' in allk: cls = 'b'
    elif 'arg' in allk and 'unk' not in allk: cls = 'a'
    elif 'glob' in allk and 'mem' in allk and 'unk' not in allk: cls = 'a'
    elif 'mem' in allk and 'unk' not in allk and ('arg' in allk or 'sp' not in allk): cls = 'a'
    elif 'unk' in allk: cls = 'd'
    else: cls = 'd'
    if cls == 'a' and 'mem' in allk and 'arg' not in allk: txt = ('GLOBAL/MEMORY STATE (IMG=image-relative global): ' if 'glob' in allk else 'MEMORY STATE: ') + txt
    return (cls, txt, ' ; '.join(chain[:4]))


HAND_PRE = {'_PPStreamAddLabel': 'HAND-VERIFIED (near_ctx 1000/1000 trials st=10 both sides): arg2 (r5, length) small so the allocation of arg2+0x15 succeeds (else stb to NULL faults), valid object at *(arg0+0x20) (to _PPStreamChunkListGetMaxIndex), valid object at *(arg0+0x24) (read after the memmove)'}
NORET = ('abort', 'exit', '_exit', '__cxa_throw', '__cxa_rethrow', '_Unwind_Resume', '__assert', '__assert_rtn', 'longjmp', '_longjmp', 'siglongjmp', '__cxa_pure_virtual', '__cxa_call_unexpected', '__terminate', '_Unwind_RaiseException', 'terminate', '__cxa_bad_cast', '__cxa_bad_typeid')


def stub_name(img, addr, names):
    if addr in names: return names[addr]
    raw = img.read(addr, 24)
    if not raw or len(raw) < 24: return 'sub_%x' % addr
    w = struct.unpack('>6I', raw)
    try:
        if (w[0] >> 26) == 31 and (w[2] >> 26) == 31 and (w[3] >> 26) == 15 and (w[5] >> 26) == 33:
            hi = sx(w[3] & 0xffff, 16); lo = sx(w[5] & 0xffff, 16)
            lp = (addr + 8 + hi * 65536 + lo) & 0xffffffff
            for sct in img.secs:
                if sct['addr'] <= lp < sct['addr'] + sct['size'] and (sct['flags'] & 0xff) in (6, 7):
                    ix = sct['r1'] + (lp - sct['addr']) // 4
                    return 'import:' + img.syms[img.indirect[ix]]['name']
    except Exception: pass
    return 'sub_%x' % addr


def callee_of_pred(fn, B, img, names):
    out = []
    for q in fn.pred.get(B, []):
        la = fn.blk_end[q] - 4; w = fn.W(la)
        if (w >> 26) == 18 and (w & 1): out.append(stub_name(img, decode_branch(w, la)[1], names))
        elif (w >> 26) == 19 and (w & 1): out.append('indirect-call')
    return out



def path_derefs(fn, B, limit=6):
    """memory words of arguments dereferenced on the straight-line path entry..B: the objects the trial must provide"""
    out = []; blk = B; hops = 0; chain = []
    while hops < 60:
        chain.append(blk)
        ps = fn.pred.get(blk, [])
        if len(ps) != 1: break
        blk = ps[0]; hops += 1
    for blk in reversed(chain):
        end = B if blk == B else fn.blk_end[blk]
        for a in range(blk, end, 4):
            w = fn.W(a); op = w >> 26
            if op in (32, 34, 36, 38, 40, 42, 44, 33, 35, 37, 39, 41, 43, 45, 46, 47):
                ra = (w >> 16) & 31; off = sx(w & 0xffff, 16)
                e = trace(fn, ra, blk, a)
                if e[0] == 'arg':
                    t = '*(arg%d%+d)' % (e[1], off) if off else '*(arg%d)' % e[1]
                    if t not in out: out.append(t)
                elif e[0] == 'ret':
                    t = '*(ret(%s)%+d)' % (e[1], off)
                    if t not in out: out.append(t)
            if len(out) >= limit: return out
    return out

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--stock', required=True); ap.add_argument('--extent', required=True); ap.add_argument('--ledger', required=True)
    ap.add_argument('--coverage', required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--max-unc', type=int, default=5); ap.add_argument('--corpus', default='libGLProgrammability')
    a = ap.parse_args()
    img = machoutil.load(a.stock)
    ext = {}
    for l in open(a.extent):
        q = l.rstrip('\n').split('\t')
        if not l.startswith('#') and q[0] == a.corpus:
            ext[q[2]] = (int(q[1], 16), int(q[3]), int(q[4]), q[5])
    state = {}
    for l in open(a.ledger):
        q = l.rstrip('\n').split('\t')
        if q[0] == a.corpus: state[q[1]] = q[5]
    unc = {}
    for f in a.coverage.split(','):
        for l in open(f):
            p = l.rstrip('\n').split('\t')
            if l.startswith('#') or len(p) < 5: continue
            u = set() if p[4] == '-' else set(p[4].split(','))
            unc[p[1]] = (unc[p[1]] & u) if p[1] in unc else u
    names = {}
    for l in open(a.extent):
        q = l.rstrip('\n').split('\t')
        if not l.startswith('#') and q[0] == a.corpus: names[int(q[1], 16)] = q[2]
    rows = []
    for name, u in sorted(unc.items()):
        if not (1 <= len(u) <= a.max_unc): continue
        if state.get(name) in ('VERIFIED-DIFFERENTIAL', 'PROVEN-STATIC', 'PROVEN-SEMANTIC'): continue
        if name not in ext: continue
        ad, ls, gap, cl = ext[name]
        sz = max(ls, gap if cl in ('TRUNCATED', 'PAD') else 0)
        try: ws = load_func(img, ad, sz)
        except Exception as e: rows.append((name, '-', 'd', 'cannot load: %s' % e, '')); continue
        fn = Fn(ad, ws)
        for b in sorted(u):
            B = int(b, 16)
            if B not in fn.blk_end: rows.append((name, b, 'd', 'not a block leader of the rebuilt CFG', '')); continue
            c, t, ch = triage_block(fn, B)
            if t.startswith('no conditional guard'):
                cs = callee_of_pred(fn, B, img, names)
                if cs:
                    base = cs[0].replace('import:', '')
                    if base.lstrip('_') in [n.lstrip('_') for n in NORET]: c, t = 'c', 'continuation after call to %s, which does not return' % cs[0]
                    else: c, t = ('b' if any(k in cs[0].lower() for k in ('error', 'unwind', 'alloc', 'throw', 'abort', 'assert')) else 'd'), 'straight-line continuation after call to %s: reached only if that callee returns normally (hit-trace Dec 18: random-arg trials fault in the code before it, stock and rebuilt alike (st=10/11): needs valid args/objects so the earlier code runs to completion)' % cs[0]
                else: c, t = 'd', 'reached by straight-line fallthrough from entry with no call or conditional: coverage artifact? (check trap placement)'
            if c == 'd' and (t.startswith('straight-line continuation') or t.startswith('reached by straight')):
                dr = path_derefs(fn, B)
                c = 'a2'
                t = ('needs valid-object/small-arg spec: the code from entry to this block faults for random args; the trial must give valid objects at ' + (', '.join(dr) if dr else '(no argument deref on the path; see callee)') + '; ' + t)
            if name in HAND_PRE and c == 'a2': t = HAND_PRE[name] + ' | tool: ' + t
            rows.append((name, b, c, t, ch))
    with open(a.out, 'w') as o:
        o.write('#function\tblock\tclass\tcondition\tguard_chain\tledger_state\n')
        for r in rows: o.write('\t'.join(r) + '\tUNREACHED-NOT-RUN\n')
    cnt = collections.Counter(r[2] for r in rows)
    print('%d blocks in %d functions: %s' % (len(rows), len({r[0] for r in rows}), dict(cnt)))


if __name__ == '__main__':
    main()
