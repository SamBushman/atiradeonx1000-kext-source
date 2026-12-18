#!/usr/bin/env python3
"""gld_callee_stubs.py PAIRING STOCK.dis HEAD.dis HEAD.nm [VALUE] -> per pair, the SADDR=RADDR pairs for FNFUZZ_STUBFN that stub every direct callee (bl) of the stock function and of its head piece, matched by call order (a pair whose
callee counts differ is skipped with a message). Purpose (fork G, Dec 18): the object web behind a Loop/Lane constructor is 5+ objects deep; stubbing the callees identically in both images, each callee a separately-paired function, tests the function's OWN code (stores, vtable word, field copies) compositionally. The stubbed callees return VALUE (default 0x50001000: a valid zeroed arena address, so a returned pointer can be dereferenced)."""
import sys, re
sys.argv += [] ; exec(open(__file__.replace('gld_callee_stubs.py', 'gld59_pair_check.py')).read().split("print('function")[0].replace("S = load(sys.argv[2]); H = load(sys.argv[3])", "S = load(sys.argv[2]); H = load(sys.argv[3])"))
nm = {}
for l in open(sys.argv[4]):
    t = l.split()
    if len(t) == 3 and t[1] in 'TtSs': nm[t[2]] = int(t[0], 16)
val = sys.argv[5] if len(sys.argv) > 5 else '0x50001000'
def calls(d, a, n):
    r = []
    for o in range(a, a + n, 4):
        if o in d and d[o][0] == 'bl':
            t = d[o][1].split('\t')[0].strip()
            if 'stub for' in d[o][1] or 'Unwind_Resume' in d[o][1]: continue
            try: r.append(int(t, 0))
            except ValueError: r.append(nm.get(t))
    return r
for l in list(open(sys.argv[1]))[1:]:
    t = l.rstrip('\n').split('\t')
    if t[5] != 'COUNT-MATCH': continue
    sa = int(t[1], 16); ss = max(int(t[2]), extent(sa)); ha, hs = t[4].split('+'); ha = int(ha, 16); hs = int(hs)
    cs = calls(S, sa, ss); ch = calls(H, ha, hs)
    if len(cs) != len(ch) or None in ch: print('%s\tSKIP\tstock callees %d head callees %d%s' % (t[0], len(cs), len(ch), ' (unresolved head name)' if None in ch else '')); continue
    pairs = []
    for a, b in zip(cs, ch):
        p = '%x=%x:%s' % (a, b, val)
        if p not in pairs: pairs.append(p)
    print('%s\t%s' % (t[0], ','.join(pairs)))
