#!/usr/bin/env python3
"""proof_extent_audit.py - for every closed VERIFIED-DIFFERENTIAL row: blocks_total credited in the ledger notes ('x/y blocks hit') vs the block count of the TRUE extent (CFG-reachable blocks over the stock gap to the next function start,
jump tables included).  y != true count => the coverage was taken over a ledger-size (or otherwise wrong) map.  Usage: proof_extent_audit.py STOCK_DIR EXTENT_CHECK.tsv > audit.tsv"""
import os, re, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import machoutil, proof_cov
from proof_extent import STOCK
stock, ext = sys.argv[1], sys.argv[2]
gap = {}
for l in open(ext):
    q = l.rstrip('\n').split('\t')
    if not l.startswith('#') and len(q) >= 6: gap[(q[0], int(q[1], 16))] = (int(q[4]), q[5])
imgs = {}
OVR = {}   # optional 3rd arg: corpus<TAB>name<TAB>true_total<TAB>reason (functions whose code continues in a shared tail outside the gap, e.g. DList push b-into-shared-tail; F c8a1eadc)
if len(sys.argv) > 3:
    for l in open(sys.argv[3]):
        q = l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(q) >= 3: OVR[(q[0], q[1])] = int(q[2])
print('corpus\tname\taddr\tledger_size\tgap\tclass\tcredited_total\ttrue_total\tverdict')
for l in open('Userspace/PROOF_LEDGER.tsv'):
    p = l.rstrip('\n').split('\t')
    if p[0].startswith('#') or p[5] != 'VERIFIED-DIFFERENTIAL': continue
    m = re.findall(r'(\d+)/(\d+) blocks hit', p[8])
    cr = int(m[-1][1]) if m else -1
    c, ad, sz = p[0], int(p[2], 16), int(p[3]); g, cls = gap.get((c, ad), (sz, 'OK'))
    im = imgs.setdefault(c, machoutil.load(os.path.join(stock, STOCK[c])))
    raw = im.read(ad, g); ws = list(struct.unpack('>%dI' % (g // 4), raw[:g // 4 * 4]))
    while ws and ws[-1] == 0x60000000: ws.pop()
    L, fl = proof_cov.cfg(ws, ad)
    tt = OVR.get((c, p[1]), len(L))
    print('\t'.join(map(str, (c, p[1], p[2], sz, g, cls, cr, tt, 'OK' if cr == tt else ('NO-COVERAGE-NOTE' if cr < 0 else 'MISMATCH')))))
