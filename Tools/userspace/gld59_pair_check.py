#!/usr/bin/env python3
"""gld59_pair_check.py PAIRING.tsv STOCK.dis HEAD.dis -> per pair fingerprint comparison (fork G, Dec 18).
Stock PIC (bcl/mflr/addis) vs head absolute (lis/addi) code differ in size and prologue, so instructions are not compared one to one. Per function we compare:
 size ratio; the multiset of rlwinm/rlwimi (sh,mb,me) and of compare/li/andi/ori immediates >1 (data-address halves from lis/addis/addi/ori of a PIC or absolute address are dropped: those immediates are >=0x1000 in lis/addis);
 count of conditional branches, of bl calls, of loads and stores to non-stack bases, of fp ops. Verdict MATCH when the immediate and rlwinm multisets are equal and the cond-branch counts differ by <=1 and the ratio is in 0.4..1.7; else REVIEW."""
import sys, re, collections
def load(p):
    d = {}
    for l in open(p, errors='replace'):
        m = re.match(r'^([0-9a-f]{8})\t(\S+)\t?(.*)$', l.rstrip('\n'))
        if m: d[int(m.group(1), 16)] = (m.group(2), m.group(3))
    return d
def fp(d, a, size):
    imm = collections.Counter(); rl = collections.Counter(); cb = bl = mem = fpo = n = 0
    for o in range(a, a + size, 4):
        if o not in d: continue
        op, ar = d[o]; n += 1; f = ar.split(',')
        if op.startswith('rlwinm') or op.startswith('rlwimi') or op.startswith('rlwnm'): rl[(op.rstrip('.'), tuple(x for x in f[2:]))] += 1
        elif op in ('cmpwi', 'cmplwi', 'li', 'andi.', 'ori', 'addi', 'subfic', 'addic', 'addic.', 'andis.', 'oris', 'xori'):
            v = f[-1]
            try: iv = int(v, 0)
            except ValueError: continue
            if op in ('addi', 'ori') and (iv >= 0x1000 or iv < 0): continue
            if iv > 1 or iv < -1: imm[iv & 0xffff] += 1
        elif op in ('bne', 'beq', 'blt', 'bgt', 'ble', 'bge', 'bdnz', 'bdz') or (op.startswith('b') and op[-1] in '+-' and op != 'b'): cb += 1
        elif op == 'bc' or op.startswith('bne') or op.startswith('beq'): cb += 1
        elif op in ('bl',): bl += 1
        elif op.startswith(('lwz', 'stw', 'lbz', 'stb', 'lhz', 'sth', 'lha')) and not f[-1].endswith('(r1)'): mem += 1
        elif op.startswith(('fadd', 'fsub', 'fmul', 'fdiv', 'fmadd', 'fcmp', 'frsp', 'lfs', 'lfd', 'stfs', 'stfd')): fpo += 1
    return imm, rl, cb, bl, mem, fpo, n
S = load(sys.argv[2]); H = load(sys.argv[3])
import bisect
_addrs = sorted(S)
_pro = [a for a in _addrs if S[a][0] == 'mfspr' and S[a][1].startswith('r0') and S[a][1].endswith('lr') and (a - 4) in S and S[a - 4][0] in ('blr', 'b', 'bctr')]
def extent(sa):
    # the table size can end inside the function (first block): follow every branch to a target before the next prologue; tail calls (target past it) are not followed
    i = bisect.bisect_right(_pro, sa); nxt = _pro[i] if i < len(_pro) else sa + 0x10000
    seen = set(); st = [sa]; hi = sa
    while st:
        a = st.pop()
        while a in S and a not in seen and a < nxt:
            seen.add(a); op, ar = S[a]; hi = max(hi, a)
            if op in ('blr', 'bctr'): break
            if op.startswith('b') and op not in ('bl', 'bctrl', 'blrl'):
                try: t = int(ar.split(',')[-1].strip(), 0)
                except ValueError: t = None
                if t is not None and sa <= t < nxt: st.append(t)
                if op == 'b': break
            a += 4
    return hi + 4 - sa
print('function\tstock_size\thead_size\tratio\timm_equal\trlwinm_equal\tcbr(s,h)\tbl(s,h)\tmem(s,h)\tfp(s,h)\tverdict')
for l in list(open(sys.argv[1]))[1:]:
    t = l.rstrip('\n').split('\t')
    if t[5] != 'COUNT-MATCH': continue
    sa = int(t[1], 16); ss = max(int(t[2]), extent(sa)); ha, hs = t[4].split('+'); ha = int(ha, 16); hs = int(hs)
    a = fp(S, sa, ss); b = fp(H, ha, hs)
    ratio = hs / ss; ie = a[0] == b[0]; re_ = a[1] == b[1]
    ok = ie and re_ and abs(a[2] - b[2]) <= 1 and 0.4 <= ratio <= 1.7 and a[5] == b[5]
    print('\t'.join(map(str, [t[0], ss, hs, '%.2f' % ratio, ie, re_, '%d,%d' % (a[2], b[2]), '%d,%d' % (a[3], b[3]), '%d,%d' % (a[4], b[4]), '%d,%d' % (a[5], b[5]), 'MATCH' if ok else 'REVIEW'])))
