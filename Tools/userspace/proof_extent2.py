#!/usr/bin/env python3
"""proof_extent2.py - for each TRUNCATED row of extent_check.tsv: is any code reachable from the entry (proof_cov.cfg over the whole gap) located at or beyond ledger addr+size?
REACHES-BEYOND = real truncation (code outside the ledger extent / block map); DATA-TAIL = nothing reachable beyond (jump tables, literal pools, padding)."""
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil, proof_cov
from proof_extent import STOCK
a_stock = sys.argv[1]; inp = sys.argv[2]; out = sys.argv[3]
cache = {}; res = []
for l in open(inp):
    if l.startswith('#'): continue
    c, ad, nm, sz, gap, cls = l.rstrip('\n').split('\t'); ad = int(ad, 16); sz = int(sz); gap = int(gap)
    if cls != 'TRUNCATED': res.append((c, hex(ad), nm, sz, gap, cls, '-')); continue
    m = cache.setdefault(c, machoutil.load(os.path.join(a_stock, STOCK[c])))
    b = m.read(ad, gap); words = list(struct.unpack('>%dI' % (gap // 4), b[:gap // 4 * 4]))
    _, flags, seen = proof_cov.cfg(words, ad, want_seen=True)
    beyond = sorted(p for p in seen if p >= ad + sz)
    res.append((c, hex(ad), nm, sz, gap, cls, 'REACHES-BEYOND(%d insns, first %s)' % (len(beyond), hex(beyond[0])) if beyond else 'DATA-TAIL'))
with open(out, 'w') as o:
    o.write('#corpus\taddr\tname\tledger_size\tgap\tclass\treach\n')
    for r in res: o.write('\t'.join(map(str, r)) + '\n')
import collections
print(collections.Counter((r[0], r[6].split('(')[0]) for r in res if r[5] == 'TRUNCATED'))
