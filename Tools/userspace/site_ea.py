#!/usr/bin/env python3
"""site_ea.py SITES.txt OUT.tsv : CFG forward dataflow (set-valued constant propagation over every path) that resolves the effective address of
data-reference instructions in both rebuilt glprog images (A = reb/glprog_355b.dylib, B = reb/glprog_f360.dylib), then compares section / symbol+offset /
pointed-to bytes (C string, or normalised words).  SITES.txt lines: `NAMEPREFIX IDX ...` (H's unres_check.out format; IDX = instruction index in the function).
Verdict: IDENTICAL (every path resolves, both images reach the same symbol+off class and the same content), DIFFERENT (resolved on all paths and the
target sets differ in symbol/content), AMBIGUOUS (some path's base register could not be resolved)."""
import sys, re, struct
sys.path.insert(0, __import__('os').path.dirname(__file__))
from site_ea_common import *   # A, B, md, dsa, dsb, trace, secname, near, words, cstr, dyld helpers

MAXSET = 16
TOP = None
VOLATILE = ['r0'] + ['r%d' % i for i in range(3, 13)]


def parse_mem(op):
    m = re.match(r'\s*(-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', op)
    return (int(m.group(1), 0), m.group(2)) if m else None


def union(a, b):
    if a is TOP or b is TOP: return TOP
    s = a | b
    return s if len(s) <= MAXSET else TOP


def merge(s1, s2):
    """merge two states (regs dict, slots dict); absent = TOP"""
    r = {}
    for k in s1[0].keys() & s2[0].keys():
        v = union(s1[0][k], s2[0][k])
        if v is not TOP: r[k] = v
    sl = {}
    for k in s1[1].keys() & s2[1].keys():
        v = union(s1[1][k], s2[1][k])
        if v is not TOP: sl[k] = v
    return (r, sl)


def sget(st, reg):
    if reg in ('r0',) : pass
    return st[0].get(reg)


def step(m, i, st, next_addr):
    """transfer function for instruction i; returns new state (regs, slots)"""
    regs, slots = dict(st[0]), dict(st[1])
    mn = i.mnemonic
    o = [x.strip() for x in i.op_str.split(',')]
    def setv(r, v):
        if v is TOP or v is None: regs.pop(r, None)
        else: regs[r] = v
    def getv(r):
        return regs.get(r)
    if mn in ('bl', 'bdnzl', 'bcl', 'bctrl', 'blrl', 'bdzl', 'bcctrl'):
        pic = False
        try:
            if int(o[-1], 0) == i.address + 4: pic = True
        except Exception: pass
        if pic:
            regs['LR'] = frozenset([i.address + 4])
        else:
            for r in VOLATILE: regs.pop(r, None)
            regs.pop('LR', None)
        return (regs, slots)
    if mn == 'mflr':
        setv(o[0], getv('LR')); return (regs, slots)
    if mn == 'mtlr':
        setv('LR', getv(o[0])); return (regs, slots)
    if mn == 'li':
        setv(o[0], frozenset([int(o[1], 0) & 0xffffffff])); return (regs, slots)
    if mn == 'lis':
        setv(o[0], frozenset([(int(o[1], 0) << 16) & 0xffffffff])); return (regs, slots)
    if mn in ('addis', 'addi', 'la') and len(o) == 3:
        imm = int(o[2], 0)
        if mn == 'addis': imm = (imm << 16)
        elif imm >= 0x8000: imm -= 0x10000
        if o[1] == 'r0' and mn != 'la' or o[1] == '0':
            setv(o[0], frozenset([imm & 0xffffffff]))
        else:
            b = getv(o[1])
            setv(o[0], None if b is None else frozenset((x + imm) & 0xffffffff for x in b))
        return (regs, slots)
    if mn == 'mr' or (mn == 'or' and len(o) == 3 and o[1] == o[2]):
        setv(o[0], getv(o[1])); return (regs, slots)
    if mn == 'ori' and len(o) == 3:
        b = getv(o[1]); setv(o[0], None if b is None else frozenset(x | int(o[2], 0) for x in b)); return (regs, slots)
    if mn == 'add' and len(o) == 3:
        a, b = getv(o[1]), getv(o[2])
        setv(o[0], None if (a is None or b is None) else frozenset((x + y) & 0xffffffff for x in a for y in b)); return (regs, slots)
    mem = parse_mem(o[-1]) if len(o) >= 2 else None
    if mn in ('lwz', 'lwzu', 'lbz', 'lhz', 'lha', 'lfs', 'lfd') and mem:
        d, rb = mem
        if mn == 'lwz':
            if rb == 'r1':
                setv(o[0], slots.get(d))
            else:
                b = getv(rb)
                vals = set(); ok = b is not None
                if ok:
                    for x in b:
                        ea = (x + d) & 0xffffffff
                        sn = secname(m, ea)[0]
                        if sn and ('nl_symbol_ptr' in sn or 'la_symbol_ptr' in sn):
                            try: vals.add(struct.unpack('>I', m.read(ea, 4))[0])
                            except Exception: ok = False
                        else: ok = False
                setv(o[0], frozenset(vals) if ok and vals else None)
        else:
            if not o[0].startswith('f'): regs.pop(o[0], None)
        if mn == 'lwzu': regs.pop(mem[1], None)
        return (regs, slots)
    if mn in ('stw', 'stwu') and mem and mem[1] == 'r1':
        d = mem[0]
        v = getv(o[0])
        if mn == 'stwu':
            slots = {}      # frame moved: forget slots
        if v is not None: slots[d] = v
        else: slots.pop(d, None)
        return (regs, slots)
    if mn in ('stb', 'sth', 'stfs', 'stfd', 'stmw', 'stwx') and mem and mem[1] == 'r1':
        d = mem[0]
        for k in list(slots):
            if d - 8 < k < d + 8: slots.pop(k, None)
        return (regs, slots)
    if mn == 'lmw' and mem:
        n = int(o[0][1:])
        for r in range(n, 32): regs.pop('r%d' % r, None)
        return (regs, slots)
    if mn.startswith(('st', 'cmp', 'b', 'mt', 'sync', 'isync', 'dcb', 'icb', 'nop', 'cr', 'tw', 'sc')) :
        if mn.endswith('u') and mn.startswith('st') and mem: regs.pop(mem[1], None)
        return (regs, slots)
    # any other instruction with a register destination
    if o and re.fullmatch(r'r\d+', o[0]):
        regs.pop(o[0], None)
    if mn.endswith('u') and mem: regs.pop(mem[1], None)
    return (regs, slots)


def solve(m, ins):
    base = ins[0].address
    n = len(ins)
    idx = {i.address: k for k, i in enumerate(ins)}
    succ = [[] for _ in range(n)]
    targets = set()
    for k, i in enumerate(ins):
        mn = i.mnemonic; o = i.op_str
        try: t = int(o.split(',')[-1], 0)
        except Exception: t = None
        if mn in ('b', 'ba'):
            if t in idx: succ[k].append(idx[t]); targets.add(idx[t])
        elif mn in ('blr', 'blrl'):
            pass
        elif mn in ('bctr',):
            # tail call through a vtable slot (mtctr/mr r12,r0 just before) has no in-function successor; otherwise a switch: any block leader
            prev = ' '.join(x.mnemonic + ' ' + x.op_str for x in ins[max(0, k - 4):k])
            if 'lwzx' in prev and 'add' in prev: pass
            elif 'mr r12' in prev: pass
            else: succ[k].append('ALL')
        elif mn.startswith('b') and mn not in ('bl', 'bla', 'bctrl') and not mn.startswith(('bdnzl', 'bcl')):
            if t in idx: succ[k].append(idx[t]); targets.add(idx[t])
            if k + 1 < n: succ[k].append(k + 1)
        else:
            if k + 1 < n: succ[k].append(k + 1)
    refd = set(targets)
    for k in range(n):
        for x in succ[k]:
            if x != 'ALL': refd.add(x)
    for k in range(1, n):
        if k not in refd and ins[k - 1].mnemonic in ('b', 'blr', 'bctr', 'ba') and ins[k].mnemonic != 'nop': targets.add(k)
    for k in range(n):
        if 'ALL' in succ[k]:
            succ[k] = [x for x in succ[k] if x != 'ALL'] + sorted(targets)
    IN = [None] * n
    jt_done = set()
    IN[0] = ({}, {})
    work = [0]
    iters = 0
    while work:
        iters += 1
        if iters > 400000: break
        k = work.pop()
        out = step(m, ins[k], IN[k], None)
        if ins[k].mnemonic == 'bctr' and k not in jt_done:
            jt_done.add(k)
            tb = None
            for q in range(max(0, k - 3), k):
                if ins[q].mnemonic == 'add':
                    oo = [x.strip() for x in ins[q].op_str.split(',')]
                    if oo[1] == oo[0] and IN[k][0].get(oo[2]): tb = IN[k][0][oo[2]]
            if tb:
                lo, hi = ins[0].address, ins[-1].address
                for t0 in tb:
                    cnt = 4096; strict = True
                    for q in range(max(0, k - 12), k):
                        if ins[q].mnemonic == 'cmplwi':
                            try: cnt = int(ins[q].op_str.split(',')[-1], 0) + 1; strict = False
                            except Exception: pass
                    for e in range(0, cnt):
                        try: w = struct.unpack('>i', m.read(t0 + 4 * e, 4))[0]
                        except Exception: break
                        t = (t0 + w) & 0xffffffff
                        if not (lo <= t <= hi):
                            if strict: break
                            continue
                        if t in idx and idx[t] not in succ[k]: succ[k].append(idx[t])
        for s in succ[k]:
            if IN[s] is None:
                IN[s] = out; work.append(s)
            else:
                mg = merge(IN[s], out)
                if mg != IN[s]:
                    IN[s] = mg; work.append(s)
    return IN


def site_ea(m, ins, IN, k):
    i = ins[k]; o = [x.strip() for x in i.op_str.split(',')]; mn = i.mnemonic
    st = IN[k]
    if st is None: return None, 'unreachable'
    mem = parse_mem(o[-1]) if len(o) >= 2 else None
    if mn in ('addi', 'la') and len(o) == 3:
        imm = int(o[2], 0); imm = imm - 0x10000 if imm >= 0x8000 else imm; rb = o[1]
    elif mem:
        imm, rb = mem
    else: return None, 'notmem'
    if rb == 'r0': return frozenset([imm & 0xffffffff]), ''
    b = st[0].get(rb)
    if b is None: return None, 'base %s unresolved on some path' % rb
    return frozenset((x + imm) & 0xffffffff for x in b), ''


def describe(m, ds, ea):
    sec = secname(m, ea)
    nb = near(m, ds, ea)
    cs = cstr(m, ea) if sec[0] and 'cstring' in sec[0] else None
    try: raw = m.read(ea, 8).hex()
    except Exception: raw = '?'
    return dict(sec=sec[0], secoff=sec[1], sym=nb, cstr=cs, words=words(m, ds, ea, 2), raw=raw)


def same(da, db):
    if da['sec'] != db['sec']: return False
    if da['cstr'] is not None or db['cstr'] is not None: return da['cstr'] == db['cstr']
    sa, sb = da['sym'], db['sym']
    if sa and sb and sa[0] == sb[0] and sa[1] == sb[1] and da['words'] == db['words']: return True
    return da['words'] is not None and da['words'] == db['words'] and da['raw'] == db['raw']


def trace_full(m, name):
    cand = [s for s in m.syms if s['name'] in (name, '_' + name, '__' + name) and (s['type'] & 0xe) == 0xe]
    if not cand: return None
    base, code = body(m, cand[0])
    md2 = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN); md2.skipdata = True
    ins = list(md2.disasm(code, base))
    return base, ins


def main():
    sites = []
    for l in open(sys.argv[1]):
        f = l.split()
        if len(f) < 2 or not f[1].isdigit(): continue
        sites.append((f[0], int(f[1])))
    cache = {}
    names = [l.strip() for l in open('/home/sam/g5logs/proof_ledger/t13/names23.txt')]
    out = ['function\tsite\tinsn_A\tinsn_B\tEA_A\tEA_B\tsymbol_A\tsymbol_B\tcontent_A\tcontent_B\tverdict']
    counts = {}
    for pre, k in sites:
        full = [n for n in names if n.startswith(pre)]
        if not full: out.append('%s\t%d\t\t\t\t\t\t\t\t\tNOFUNC' % (pre, k)); continue
        n = full[0]
        if n not in cache:
            ta, tb = trace_full(A, n), trace_full(B, n)
            cache[n] = (ta[1], tb[1], solve(A, ta[1]), solve(B, tb[1]))
        ia, ib, INa, INb = cache[n]
        ea_a, why_a = site_ea(A, ia, INa, k); ea_b, why_b = site_ea(B, ib, INb, k)
        if ea_a is None or ea_b is None:
            v = 'AMBIGUOUS (%s | %s)' % (why_a, why_b)
            out.append('%s\t%d\t%s\t%s\t\t\t\t\t\t\t%s' % (n[:60], k, ia[k].mnemonic + ' ' + ia[k].op_str, ib[k].mnemonic + ' ' + ib[k].op_str, v))
            counts['AMBIGUOUS'] = counts.get('AMBIGUOUS', 0) + 1; continue
        da = [describe(A, dsa, e) for e in sorted(ea_a)]; db = [describe(B, dsb, e) for e in sorted(ea_b)]
        # each A target must have a same() partner in B and vice versa
        okA = all(any(same(x, y) for y in db) for x in da); okB = all(any(same(x, y) for x in da) for y in db)
        v = 'IDENTICAL' if (okA and okB) else 'DIFFERENT'
        counts[v] = counts.get(v, 0) + 1
        fa = ';'.join('%x' % e for e in sorted(ea_a)); fb = ';'.join('%x' % e for e in sorted(ea_b))
        sa_ = ';'.join('%s+%x' % (d['sym'][0][:40], d['sym'][1]) if d['sym'] else '?' for d in da)
        sb_ = ';'.join('%s+%x' % (d['sym'][0][:40], d['sym'][1]) if d['sym'] else '?' for d in db)
        ca_ = ';'.join((repr(d['cstr'][0]) if d['cstr'] else d['raw']) for d in da)
        cb_ = ';'.join((repr(d['cstr'][0]) if d['cstr'] else d['raw']) for d in db)
        out.append('%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s' % (n[:60], k, ia[k].mnemonic + ' ' + ia[k].op_str, ib[k].mnemonic + ' ' + ib[k].op_str, fa, fb, sa_, sb_, ca_, cb_, v))
    open(sys.argv[2], 'w').write('\n'.join(out) + '\n')
    print(counts)


if __name__ == '__main__':
    main()
