#!/usr/bin/env python3
"""retreg_def_diff.py STOCK.dis STOCK_LEDGER.tsv REBUILT.dis REBUILT.nm [extra_ledger.tsv...]  (fork G, Dec 19: dropped-return-value audit)

For every function in both images: which of the return registers r3 / f1 carry an explicitly DEFINED value on some path to a `blr`
(state X = last write is a non-call instruction, C = last write is a call / tail call = whatever the callee returns, E = never written since entry),
and, for every callee, how many call sites USE the returned r3 / f1 (read before write, or passed to the next call, or returned by the caller).
Reuses the CFG / jump-table decoding / callee live-in machinery of argreg_livein_diff.py (same inputs).
Output (stdout TSV):  FUNC  stock_addr  rebuilt_addr  class  detail
  RETDROP    stock has an X path for r3 (f1), rebuilt has neither X nor C                      -> function dropped its return value
  RETCALLONLY stock X, rebuilt only C (returns the callee's value, never defines its own)      -> usually fine (tail/forwarding), listed for triage
  RETCLASS   stock returns in f1 (X) and rebuilt in r3 only (or vice versa)                    -> int/float class change
  USEDROP    stock callers use the result of FUNC at >=1 sites, rebuilt callers at 0 sites (rebuilt calls >=1)   -> call sites dropped the consumer
Each row ends with  stockuse=a/b rebuiltuse=c/d  (used call sites / call sites)."""
import sys, re, bisect, os
sdis, sled, rdis, rnm = sys.argv[1:5]; extra = sys.argv[5:]
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'argreg_livein_diff.py')).read()
cut = src.index('def ledger(')
sys.argv = ['x', sdis, sled, rdis, rnm] + extra
exec(compile(src[:cut], 'argreg_core', 'exec'))
E_, X_, C_, P_ = 1, 2, 4, 8   # P = last r3 write is a pointer bump `addi r3,rN,k` (k != 0), counted as X too
R3, F1 = 0, 8          # TRK bit indexes: r3 -> 0, f1 -> 8

def tables(s, lo, hi):
    """bctr address -> list of decoded jump-table targets (same decode as argreg_livein_diff)"""
    pcs = [a for a in s.addrs if lo <= a < hi]; res = {}
    picv = {}; lastbcl = None
    for x in pcs:
        op, ar = s.ins[x]
        if op == 'bcl' and ar.startswith('20,31,'): lastbcl = x + 4
        elif op == 'mfspr' and ar.endswith(',lr') and lastbcl is not None: picv[ar.split(',')[0]] = lastbcl; lastbcl = None
    for a in pcs:
        if not (s.ins[a][0].startswith('bctr') and not s.ins[a][0].startswith('bctrl')): continue
        k = s.idx[a]; look = [s.addrs[x] for x in range(max(0, k - 14), k)]
        lis = {}; base = None
        for x in look:
            op, ar = s.ins[x]
            m1 = re.match(r'(r\d+),(0x[0-9a-f]+)$', ar) if op == 'lis' else None
            if m1: lis[m1.group(1)] = int(m1.group(2), 16) << 16
            m3 = re.match(r'(r\d+),(r\d+),(0x[0-9a-f]+)$', ar) if op == 'addis' else None
            if m3 and m3.group(2) in picv: lis[m3.group(1)] = (picv[m3.group(2)] + (int(m3.group(3), 16) << 16)) & 0xffffffff
            m2 = re.match(r'(r\d+),(r\d+),(0x[0-9a-f]+|-?\d+)$', ar) if op == 'addi' else None
            if m2 and m2.group(2) in lis:
                v = int(m2.group(3), 16) if m2.group(3).startswith('0x') else int(m2.group(3))
                if v >= 0x8000: v -= 0x10000
                lis[m2.group(1)] = (lis[m2.group(2)] + v) & 0xffffffff; base = lis[m2.group(1)]
        nmax = None
        for x in look:
            if s.ins[x][0] == 'cmplwi':
                mm = re.match(r'cr\d,r\d+,(0x[0-9a-f]+|\d+)$', s.ins[x][1])
                if mm: nmax = int(mm.group(1), 0) + 1
        tg = []
        if base is not None and nmax is not None:
            x = base
            while x in s.ins and s.ins[x][0] == '.long' and len(tg) < nmax:
                try: off = int(s.ins[x][1], 16)
                except ValueError: break
                if off >= 0x80000000: off -= 1 << 32
                t = (base + off) & 0xffffffff
                if lo <= t < hi: tg.append(t)
                x += 4
        res[a] = tg
    return res

def retstates(s, lo, hi):
    """-> (state set of r3 at blr paths, state set of f1, number of blr/tail exits seen)"""
    pcs = [a for a in s.addrs if lo <= a < hi]
    if not pcs: return None
    tb = tables(s, lo, hi)
    st = {}; work = []
    def push(a, v):
        if a < lo or a >= hi or a not in s.ins: return
        o = st.get(a); n = (o or (0, 0)); nv = (n[0] | v[0], n[1] | v[1])
        if o is None or nv != o: st[a] = nv; work.append(a)
    out3 = 0; outf = 0; exits = 0
    push(lo, (E_, E_))
    while work:
        a = work.pop(); s3, sf = st[a]
        u, d, kind = s.sem[a]; base, t = s.branches(a)
        op = s.ins[a][0]
        tail = base == 'b' and (t is None or t < lo or t >= hi)
        if kind == 'call' or tail:
            n3, nf = (C_, C_)
        else:
            n3 = (X_ | (P_ if re.match(r'r3,r\d+,(0x[0-9a-f]+|-?[1-9]\d*)$', s.ins[a][1]) and op in ('addi', 'addis') and not re.match(r'r3,r\d+,0x0$', s.ins[a][1]) else 0)) if d >> R3 & 1 else s3
            nf = X_ if d >> F1 & 1 else sf
        if tail and t is not None and t in s.ins and t not in s.funcs:
            # tail jump into a shared epilogue block that is not a function start (common `addi r3,r3,4; blr` tails): walk it and apply its r3 / f1 writes
            q = t; n = 0; c3, cf = s3, sf; okb = False
            while q in s.ins and n < 24:
                u2, d2, k2 = s.sem[q]; b2, t2 = s.branches(q)
                if k2 == 'call': break
                if b2 == 'blr': okb = True; break
                if b2.startswith('b'): break
                if d2 >> R3 & 1: c3 = X_ | (P_ if s.ins[q][0] in ('addi', 'addis') and re.match(r'r3,r\d+,(0x[0-9a-f]*[1-9a-f][0-9a-f]*|-?[1-9]\d*)$', s.ins[q][1]) else 0)
                if d2 >> F1 & 1: cf = X_
                q += 4; n += 1
            if okb: n3, nf = c3, cf; tail = False; base = 'blr'; s3, sf = c3, cf
        if base == 'blr' or tail:
            exits += 1; out3 |= n3 if base != 'blr' else s3; outf |= nf if base != 'blr' else sf
            if tail: continue
            continue
        if base == 'bctr':
            for t2 in tb.get(a, []): push(t2, (s3, sf))
            if not tb.get(a): out3 |= s3; outf |= sf; exits += 1   # undecodable (indirect tail call): count as an exit with the live state
            continue
        nxt = (n3, nf)
        if t is not None:
            push(t, nxt)
            if base == 'b': continue
        push(a + 4, nxt)
    return out3, outf, exits

def uses(s, funcs_by_addr, pass_counts=False):
    """callee address -> [call sites, sites using the returned r3, sites using f1]; scan forward from each direct `bl` (bounded)"""
    res = {}; s.bycaller = {}
    for a, (op, ar) in s.ins.items():
        if op != 'bl': continue
        m = re.search(r'(0x[0-9a-f]+)\s*$', ar)
        if not m: continue
        t = int(m.group(1), 16)
        if t not in funcs_by_addr: continue
        # enclosing function range
        lo_hi = s.enc(a)
        if lo_hi is None: continue
        lo, hi = lo_hi
        used3 = used_f = False; unk3 = unk_f = False
        seen = set(); work = [(a + 4, 3)]   # mask bit0 = r3 live, bit1 = f1 live
        cnt = 0
        live = {a + 4: 3}
        work = [a + 4]
        while work and cnt < 600:
            p = work.pop(); cnt += 1
            if p < lo or p >= hi or p not in s.ins: continue
            mk = live[p]
            if mk == 0: continue
            u, d, kind = s.sem[p]; base, tt = s.branches(p)
            if kind == 'call' or (base == 'b' and (tt is None or tt < lo or tt >= hi)):
                if tt is not None and tt in s.funcs: cr = s.callreads(p, tt, 2)
                else:
                    cr = 0                      # unresolved callee (indirect bctrl / stub / not in the ledger): NOT counted as a consumer, but recorded as UNKNOWN
                    if mk & 1: unk3 = True
                    if mk & 2: unk_f = True
                if mk & 1 and cr >> R3 & 1: used3 = True
                if mk & 2 and cr >> F1 & 1: used_f = True
                if kind == 'call': mk = 0
                else: continue
            else:
                if mk & 1 and u >> R3 & 1: used3 = True
                if mk & 2 and u >> F1 & 1: used_f = True
                if d >> R3 & 1: mk &= ~1
                if d >> F1 & 1: mk &= ~2
            if base == 'blr':
                # stock side: returning the value untouched is not a consumer (void API functions leave r3/f1 as-is); rebuilt side: it IS counted
                # (a rebuilt caller that `return callee()`s the value consumes it as its own return value; the stock caller used it explicitly)
                if pass_counts:
                    if mk & 1: used3 = True
                    if mk & 2: used_f = True
                continue
            if base == 'bctr': continue
            nxt = []
            if tt is not None:
                nxt.append(tt)
                if base == 'b': nxt = [tt]
                else: nxt.append(p + 4)
            else: nxt.append(p + 4)
            for q in nxt:
                o = live.get(q, 0); n = o | mk
                if n != o: live[q] = n; work.append(q)
        u3 = used3 or unk3; uf = used_f or unk_f
        r = res.setdefault(t, [0, 0, 0, 0, 0]); r[0] += 1; r[1] += used3; r[2] += used_f; r[3] += (unk3 and not used3); r[4] += (unk_f and not used_f)
        c = s.bycaller.setdefault((lo, t), [0, 0, 0, 0, 0]); c[0] += 1; c[1] += used3; c[2] += used_f; c[3] += (unk3 and not used3); c[4] += (unk_f and not used_f)
    return res

def encl_builder(s, funcs):
    starts = sorted(funcs)
    def enc(a):
        i = bisect.bisect_right(starts, a) - 1
        if i < 0: return None
        lo = starts[i]; hi = funcs[lo]
        return (lo, hi) if lo <= a < hi else None
    return enc

def ledger(path, ext):
    d = {}
    for p in [path] + ext:
        for l in open(p):
            q = l.rstrip('\n').split('\t')
            if len(q) >= 3 and q[0].startswith('0x'):
                try: d[q[2]] = (int(q[0], 16), int(q[1], 0))
                except ValueError: pass
    return d
led = ledger(sled, extra)
S = Img(sdis); R = Img(rdis)
_st = sorted(a for a, _ in led.values())
def _ext(a_, sz_):
    # ledger sizes can stop short of the last instructions (blr); extend to the next function start when the gap is small
    k = bisect.bisect_right(_st, a_)
    nx = _st[k] if k < len(_st) else a_ + sz_
    return nx if 0 <= nx - (a_ + sz_) <= 0x40 else a_ + sz_
for nme, (sa_, sz_) in led.items(): S.funcs[sa_] = _ext(sa_, sz_)
syms = []
for l in open(rnm):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT': syms.append((int(p[0], 16), p[2]))
syms.sort(); saddr = [a for a, _ in syms]
for i_, (a_, _) in enumerate(syms): R.funcs.setdefault(a_, syms[i_ + 1][0] if i_ + 1 < len(syms) else a_ + 4)
def resolve(img, name2addr):
    # `bl _sym` / `b _sym` / `bc ...,_sym` print the symbol, not the address: rewrite to the hex address so the CFG / call tracking see them
    for a_, (op_, ar_) in list(img.ins.items()):
        if op_.rstrip('.') in ('b', 'bl') or op_.startswith(('bc', 'bdn', 'bdz', 'beq', 'bne', 'blt', 'bgt', 'ble', 'bge')):
            m_ = re.search(r'([A-Za-z_\.\$][\w\.\$@]*)\s*$', ar_)
            if m_ and not ar_.rstrip().endswith(tuple('0123456789abcdef')) or (m_ and not re.search(r'0x[0-9a-f]+\s*$', ar_)):
                if m_ and m_.group(1) in name2addr:
                    img.ins[a_] = (op_, ar_[:m_.start()] + '0x%x' % name2addr[m_.group(1)])
    for a_, (op_, ar_) in img.ins.items(): img.sem[a_] = sem(op_, ar_)
resolve(S, {n_: v_[0] for n_, v_ in led.items()})
resolve(R, {n_: a_ for a_, n_ in syms})
S.enc = encl_builder(S, S.funcs); R.enc = encl_builder(R, R.funcs)
byname = {}
for a, n in syms: byname.setdefault(n, a); byname.setdefault(n.lstrip('_'), a)
SU = uses(S, S.funcs); RU = uses(R, R.funcs, True)
n = 0
for name, (sa, ssz) in sorted(led.items(), key=lambda x: x[1][0]):
    ra = byname.get(name) or byname.get('_' + name)
    if ra is None: continue
    i = bisect.bisect_right(saddr, ra)
    rsz = (saddr[i] - ra) if i < len(saddr) else 0
    if rsz <= 0 or rsz > 200000: continue
    sr = retstates(S, sa, S.funcs[sa]); rr = retstates(R, ra, ra + rsz)
    if sr is None or rr is None: continue
    n += 1
    su = SU.get(sa, [0, 0, 0, 0, 0]); ru = RU.get(ra, [0, 0, 0, 0, 0])
    tag = 'stockuse=%d/%d(f%d) rebuiltuse=%d/%d(f%d) unk_s=%d/%d unk_r=%d/%d' % (su[1], su[0], su[2], ru[1], ru[0], ru[2], su[3], su[4], ru[3], ru[4])
    def stn(v): return ''.join(c for c, b in (('E', 1), ('X', 2), ('C', 4)) if v & b) or '-'
    det = 'r3 %s->%s f1 %s->%s %s' % (stn(sr[0]), stn(rr[0]), stn(sr[1]), stn(rr[1]), tag)
    row = lambda c: print('%s\t%x\t%x\t%s\t%s' % (name, sa, ra, c, det))
    if sr[0] & X_ and not rr[0] & (X_ | C_) and sr[2]: row('RETDROP_R3')
    elif sr[0] & X_ and rr[0] & C_ and not rr[0] & X_: row('RETCALLONLY_R3')
    if sr[1] & X_ and not rr[1] & (X_ | C_) and sr[2]: row('RETDROP_F1')
    elif sr[1] & X_ and rr[1] & C_ and not rr[1] & X_: row('RETCALLONLY_F1')
    if sr[1] & X_ and not rr[1] & (X_ | C_) and rr[0] & X_ and not sr[0] & X_: row('RETCLASS_F1_TO_R3')
    if su[1] > 0 and ru[0] > 0 and ru[1] == 0: row('USEDROP_R3' if not (su[3] or ru[3]) else 'UNKNOWN_USEDROP_R3')
    if su[2] > 0 and ru[0] > 0 and ru[2] == 0: row('USEDROP_F1' if not (su[4] or ru[4]) else 'UNKNOWN_USEDROP_F1')
    if (su[3] or ru[3]) and not su[1] and not ru[1] and (sr[0] & X_ or rr[0] & X_ or su[0] or ru[0]): row('UNKNOWN_CONSUMER_R3')
    if rr[0] & P_ and not sr[0] & P_ and not (sr[0] & X_ and sr[0] & ~(X_|P_) == 0 and False): row('RETCURSOR_R3')
    if sr[0] & P_ and not rr[0] & P_ and rr[0] & E_ and not rr[0] & (X_ | C_): row('RETCURSOR_REV_R3')   # stock bumps r3, rebuilt returns the entry r3 unchanged (reverse of #386)
    if sr[0] & C_ and not sr[0] & (X_ | P_) and rr[0] & E_ and not rr[0] & (X_ | C_ | P_): row('RETTAILDROP_R3')   # stock returns only a callee's value, rebuilt returns the entry r3 (inlined void body)
    if os.environ.get('RETREG_ALL'): print('ALL\t%s\t%x\t%x\t%s' % (name, sa, ra, det))
# per (caller, callee) pairs present in both images (matched by name): stock caller uses the result, rebuilt caller calls the same callee but never uses it
sname = {v[0]: k for k, v in led.items()}
rname_ = {}
for a_, n_ in syms: rname_.setdefault(a_, n_)
def canon(x): return x.lstrip('_')
rby = {}
for (lo, t), v in R.bycaller.items():
    cn = rname_.get(lo); tn = rname_.get(t)
    if cn and tn: rby[(canon(cn), canon(tn))] = v
for (lo, t), v in sorted(S.bycaller.items()):
    cn = sname.get(lo); tn = sname.get(t)
    if not cn or not tn: continue
    w = rby.get((canon(cn), canon(tn)))
    if w is None: continue
    for k, nm_ in ((1, 'R3'), (2, 'F1')):
        if v[k] > 0 and w[0] > 0 and w[k] == 0:
            unk = v[k + 2] or w[k + 2]
            print('%s\t%x\t-\t%sCALLERDROP_%s\tcallee %s stock %d/%d unk %d rebuilt %d/%d unk %d' % (cn, lo, 'UNKNOWN_' if unk else '', nm_, tn, v[k], v[0], v[k + 2], w[k], w[0], w[k + 2]))
sys.stderr.write('compared %d functions\n' % n)
