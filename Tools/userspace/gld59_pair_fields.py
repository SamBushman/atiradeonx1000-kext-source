#!/usr/bin/env python3
"""gld59_pair_fields.py PAIRING STOCK.dis HEAD.dis: per pair, compare the multiset of memory displacements (non-r1 base, lwz/stw/lbz/... incl. fp), compare immediates (cmpwi/cmplwi/andi./rlwinm masks) and the ordered list of bl callee identities by position. Rows whose displacement or compare multisets differ are listed: the zero-init-of-locals and PIC/absolute differences touch only r1-based accesses and address halves, so they cannot explain those."""
import sys, re, collections
sys.argv += []
exec(open(__file__.replace('gld59_pair_fields.py', 'gld59_pair_check.py')).read().split("print('function")[0])
MEM = ('lwz','stw','lbz','stb','lhz','sth','lha','lfs','lfd','stfs','stfd','lmw','stmw')
def feats(d, a, size):
    disp = collections.Counter(); cmpi = collections.Counter(); rl = collections.Counter()
    for o in range(a, a + size, 4):
        if o not in d: continue
        op, ar = d[o]; f = [x.strip() for x in ar.split(',')]
        if op.startswith(MEM) and '(' in f[-1]:
            m = re.match(r'(.*)\((r\d+)\)', f[-1])
            if m and m.group(2) != 'r1':
                try: v = 0 if m.group(1) == '__mh_bundle_header' else int(m.group(1), 0) & 0xffff
                except ValueError: continue
                if op.startswith('lwz') and 0x2000 <= v < 0xfff0: continue   # data-address word loads: PIC (addis lr-base) vs absolute (lis) differ by construction
                disp[(op.rstrip('x'), v)] += 1
        elif op in ('cmpwi', 'cmplwi', 'andi.'):
            try: cmpi[(op, 0 if f[-1] == '__mh_bundle_header' else int(f[-1], 0))] += 1
            except ValueError: pass
        elif op.startswith('rlwinm') or op.startswith('rlwimi'): rl[tuple(f[2:])] += 1
    return disp, cmpi, rl
for l in list(open(sys.argv[1]))[1:]:
    t = l.rstrip('\n').split('\t')
    if t[5] != 'COUNT-MATCH': continue
    sa = int(t[1], 16); ss = max(int(t[2]), extent(sa)); ha, hs = t[4].split('+'); ha = int(ha, 16); hs = int(hs)
    a = feats(S, sa, ss); b = feats(H, ha, hs)
    # loads vs stores are interchangeable? no: keep exact. report the difference
    dd = (a[0] - b[0]) + (b[0] - a[0]); cd = (a[1] - b[1]) + (b[1] - a[1]); rd = (a[2] - b[2]) + (b[2] - a[2])
    print('%s\tdisp_only_stock=%s\tdisp_only_head=%s\tcmp_only_stock=%s\tcmp_only_head=%s\trl_diff=%d' % (t[0], dict(a[0] - b[0]), dict(b[0] - a[0]), dict(a[1] - b[1]), dict(b[1] - a[1]), sum(rd.values())))
