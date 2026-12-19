#!/usr/bin/env python3
"""argreg_livein_diff.py STOCK.dis STOCK_LEDGER.tsv REBUILT.dis REBUILT.nm [extra_ledger.tsv...]  (fork G, #380)

For every function present in both images, computes which argument registers (r3..r10, f1..f13) the function READS before writing them on some path
from its entry (forward may-be-unwritten propagation over the control-flow graph; `bl`/`bctrl` clobber the volatile registers and are NOT counted as
reads; jump-table arms, reachable only through `bctr`, are seeded as extra entries), in the stock image and in the rebuilt image, and prints the
functions whose sets differ:
  STOCKONLY  the stock reads the entry value itself, the rebuilt neither reads nor passes it to a call / tail call   (a parameter the corpus dropped to a local: glBitmap_impl xorig/yorig, #380)
  REBUILTONLY the rebuilt itself reads an argument register the stock neither reads nor passes on (the rebuilt C reads a parameter that does not exist / an uninitialised value)
Stock extents come from the corpus ledger (`addr<TAB>size<TAB>name...`), rebuilt extents from the sorted text symbols of `nm -n`.
Output TSV: name  stock_addr  rebuilt_addr  class  registers"""
import sys, re, bisect, os
sdis, sled, rdis, rnm = sys.argv[1:5]; extra = sys.argv[5:]
TRK = {('r', i): i - 3 for i in range(3, 11)}
TRK.update({('f', i): 8 + i - 1 for i in range(1, 14)})
NAMES = {v: k for k, v in TRK.items()}
def rname(b): k = NAMES[b]; return '%s%d' % k
STORE = re.compile(r'^(st|dcb|icbi|tw|cmp|fcmp|mt|sync|isync|eieio|mcrf|cr|b|trap)')
UPD = re.compile(r'^(l[bhwf][a-z]*u|lfsu|lfdu|lwzu|lbzu|lhzu)x?$')
REG = re.compile(r'\b([rf])(\d{1,2})\b')
def parse(path):
    ins = {}
    for l in open(path, errors='replace'):
        m = re.match(r'([0-9a-f]{8})\t(\S+)\s*(.*)', l.rstrip())
        if m: ins[int(m.group(1), 16)] = (m.group(2), m.group(3))
    return ins
def sem(op, args):
    """-> (usemask, defmask, kind) over the tracked registers"""
    base = op.rstrip('.')
    regs = [(k, int(n)) for k, n in REG.findall(args)]
    def m(rs):
        x = 0
        for r in rs:
            b = TRK.get(r)
            if b is not None: x |= 1 << b
        return x
    if base in ('bl', 'bctrl', 'bctrl-', 'blrl'): 
        vol = 0
        for b in range(21): vol |= 1 << b
        return 0, vol, 'call'
    if base in ('blr', 'bctr', 'b', 'trap') or base.startswith('b'):
        return 0, 0, 'br'
    if base.startswith('mtspr'): return m(regs), 0, 'x'
    if base.startswith(('stmw',)): return m(regs), 0, 'x'
    if base.startswith('lmw'): return 0, m(regs[:1]), 'x'
    if base.startswith('st') or base.startswith(('cmp', 'fcmp', 'mt', 'tw', 'dcb', 'icbi', 'sync', 'isync', 'eieio', 'mcrf', 'cr')):
        use = m(regs); d = 0
        if re.match(r'^st[a-z]*u', base): d = m([r for r in regs[-1:]]) if '(' in args else 0   # update form defines the base register
        return use, d, 'x'
    if not regs: return 0, 0, 'x'
    if base.startswith(('lv', 'dst', 'dss')): return m(regs), 0, 'x'   # AltiVec loads / data-stream ops: the destination is a v register (not matched by REG), every GPR matched is a SOURCE (bug fixed Dec 19: `lvx v0,0,r4` was taken as a def of r4)
    d = m(regs[:1]); u = m(regs[1:])
    if re.match(r'^(rlwimi|rldimi|rldic|fmadd|fmsub|fnmadd|fnmsub|fsel)', base) and base.startswith(('rlwimi', 'rldimi')): u |= d
    if base.startswith(('lwarx', 'stwcx')): pass
    if UPD.match(base) and '(' in args:
        d |= m(regs[-1:])
    return u, d, 'x'
class Img:
    def __init__(s, path):
        s.ins = parse(path); s.addrs = sorted(s.ins); s.idx = {a: i for i, a in enumerate(s.addrs)}; s.sem = {}; s.funcs = {}; s.memo = {}; s.first = {}
        for a, (op, ar) in s.ins.items(): s.sem[a] = sem(op, ar)
        # `bl` to the compiler's register save/restore millicode (target starts with a store/load of a callee-saved r13..r31 / f14..f31) preserves the argument registers
        for a, (op, ar) in s.ins.items():
            if op == 'bl':
                m = re.search(r'(0x[0-9a-f]+)\s*$', ar)
                t = s.ins.get(int(m.group(1), 16)) if m else None
                if t and re.match(r'^(stfd|lfd|stw|lwz|stmw|lmw)$', t[0]) and re.match(r'^(r(1[3-9]|2\d|3[01])|f(1[4-9]|2\d|3[01])),', t[1]):
                    s.sem[a] = (0, 0, 'x')
    def branches(s, a):
        op, ar = s.ins[a]; base = op.rstrip('.')
        t = None
        m = re.search(r'(0x[0-9a-f]+)\s*$', ar)
        if m and (base in ('b', 'bl') or base.startswith(('bc', 'bd', 'beq', 'bne', 'blt', 'bgt', 'ble', 'bge', 'bso', 'bns', 'bun', 'bnu'))) and base not in ('blr', 'bctr', 'bctrl', 'bl'):
            t = int(m.group(1), 16)
        return base, t
    def callreads(s, a, t, depth):
        """argument registers a call / tail call at `a` (direct target t or None) may read: the callee's own live-in (depth-limited); an unknown callee reads r3..r10 only"""
        GPRS = (1 << 8) - 1
        if t is None:
            m = re.search(r'(0x[0-9a-f]+)\s*$', s.ins[a][1]); t = int(m.group(1), 16) if m and s.ins[a][0] in ('bl', 'b') else None
        if t is None or t not in s.funcs: return GPRS
        key = (t, depth)
        if key not in s.memo:
            s.memo[key] = GPRS    # recursion guard
            s.memo[key] = s.livein(t, s.funcs[t], depth - 1) or 0
        return s.memo[key]
    def livein(s, lo, hi, calls=0):
        """registers read before written on some path from lo (plus jump-table arm seeds)"""
        pcs = [a for a in s.addrs if lo <= a < hi]
        if not pcs: return None
        unw = {}; work = []
        FULL = (1 << 21) - 1
        seen_reads = 0
        def push(a, mask):
            if a < lo or a >= hi or a not in s.ins: return
            o = unw.get(a, 0); n = o | mask
            if n != o: unw[a] = n; work.append(a)
        push(lo, FULL)
        hasbctr = any(s.ins[a][0].startswith('bctr') and not s.ins[a][0].startswith('bctrl') for a in pcs)
        def run():
            nonlocal seen_reads
            while work:
                a = work.pop(); mk = unw[a]
                u, d, kind = s.sem[a]
                base, t = s.branches(a)
                if calls and (kind == 'call' or (base == 'b' and (t is None or t < lo or t >= hi))):
                    u = s.callreads(a, t, calls)
                seen_reads |= u & mk
                if u & mk and not calls:
                    for bb in range(21):
                        if (u & mk) >> bb & 1: s.first.setdefault((lo, bb), a)
                mk2 = mk & ~d
                nxt = a + 4
                if base in ('blr', 'bctr'): continue
                if t is not None:
                    push(t, mk2)
                    if base == 'b': continue
                push(nxt, mk2)
        run()
        if hasbctr:
            # arms of a jump table: every instruction following an unconditional branch / blr that nothing reached yet is a seed
            # jump-table arms are entered only through a `bctr`: decode the table (lis/addi base, consecutive .long offsets relative to the base) and give every target the
            # registers still unwritten at that bctr; a bctr whose table cannot be decoded falls back to seeding every orphan block with the registers unwritten at it
            for a in list(pcs):
                if a not in unw or not (s.ins[a][0].startswith('bctr') and not s.ins[a][0].startswith('bctrl')): continue
                mk = unw[a]; k = s.idx[a]; base = None
                look = [s.addrs[x] for x in range(max(0, k - 14), k)]
                for rr in range(len(look)):
                    pass
                lis = {}
                picv = {}   # reg -> value of a PIC base: `bcl 20,31,.+4` then `mflr rN` anywhere earlier in the function
                lastbcl = None
                for x in pcs:
                    op, ar = s.ins[x]
                    if op == 'bcl' and ar.startswith('20,31,'): lastbcl = x + 4
                    elif op == 'mfspr' and ar.endswith(',lr') and lastbcl is not None: picv[ar.split(',')[0]] = lastbcl; lastbcl = None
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
                        if mm: nmax = (int(mm.group(1), 0) + 1)
                targets = []
                if base is not None and nmax is not None:
                    x = base
                    while x in s.ins and s.ins[x][0] == '.long' and len(targets) < nmax:
                        try: off = int(s.ins[x][1], 16)
                        except ValueError: break
                        if off >= 0x80000000: off -= 1 << 32
                        t = (base + off) & 0xffffffff
                        if lo <= t < hi: targets.append(t)
                        x += 4
                if base is not None and nmax is not None and targets:
                    for t in targets: push(t, mk)
                elif not os.environ.get('ARGREG_FALLBACK'): sys.stderr.write('undecoded table / tail bctr: %x\n' % a)   # default (Dec 19): an undecodable bctr is mostly an indirect TAIL CALL (mtctr from a loaded pointer), not a switch; the old fallback seeded every orphan block with the registers unwritten there and produced the false STOCKONLY/REBUILTONLY rows (arbNextToken, vpStateUpdateFogConstants ...)
                else:
                    prev_end = True
                    for b in pcs:
                        if b not in unw and prev_end: push(b, mk)
                        op = s.ins[b][0]; prev_end = op in ('blr', 'b') or (op.startswith('bctr') and not op.startswith('bctrl'))
                run()
        return seen_reads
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
for nme, (sa_, sz_) in led.items(): S.funcs[sa_] = sa_ + sz_
syms = []
for l in open(rnm):
    p = l.split()
    if len(p) == 3 and p[1] in 'tT': syms.append((int(p[0], 16), p[2]))
syms.sort(); saddr = [a for a, _ in syms]
for i_, (a_, _) in enumerate(syms): R.funcs.setdefault(a_, syms[i_ + 1][0] if i_ + 1 < len(syms) else a_ + 4)
byname = {}
for a, n in syms: byname.setdefault(n, a); byname.setdefault(n.lstrip('_'), a)
n = 0
for name, (sa, ssz) in sorted(led.items(), key=lambda x: x[1][0]):
    ra = byname.get(name) or byname.get('_' + name)
    if ra is None: continue
    i = bisect.bisect_right(saddr, ra)
    rsz = (saddr[i] - ra) if i < len(saddr) else 0
    if rsz <= 0 or rsz > 200000: continue
    sm = S.livein(sa, sa + ssz); rm = R.livein(ra, ra + rsz)
    if sm is None or rm is None: continue
    smc = S.livein(sa, sa + ssz, 3); rmc = R.livein(ra, ra + rsz, 3)
    n += 1
    if os.environ.get('ARGREG_ALL'):
        L = lambda m: ','.join(rname(x) for x in range(21) if m >> x & 1) or '-'
        print('ALL\t%s\t%x\t%x\tstock_direct=%s\tstock_with_calls=%s\trebuilt_direct=%s\trebuilt_with_calls=%s' % (name, sa, ra, L(sm), L(smc), L(rm), L(rmc)))
    a = sm & ~rmc; b = rm & ~smc
    if a: print('%s\t%x\t%x\tSTOCKONLY\t%s\tfirst-read %s' % (name, sa, ra, ','.join(rname(x) for x in range(21) if a >> x & 1), ' '.join('%s@%x' % (rname(x), S.first.get((sa, x), 0)) for x in range(21) if a >> x & 1)))
    if b: print('%s\t%x\t%x\tREBUILTONLY\t%s\tfirst-read %s' % (name, sa, ra, ','.join(rname(x) for x in range(21) if b >> x & 1), ' '.join('%s@%x' % (rname(x), R.first.get((ra, x), 0)) for x in range(21) if b >> x & 1)))
sys.stderr.write('compared %d functions\n' % n)
