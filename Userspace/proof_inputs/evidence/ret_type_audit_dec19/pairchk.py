#!/usr/bin/env python3
# pairchk.py ROT_LEDGER HEAD_LEDGER [HEAD_LEDGER...]  (fork H Dec 19): a rot/same control run is PAIRED with a head run only if,
# for every row of the rot ledger, a head ledger row has the same id, name, stock address, size/sig and ret type (column 4, the rebuilt
# address, is the rotated one and may differ). fnfuzz seeds trial args from the row id and sig, so any difference means different trials.
# exit 0 = paired, 1 = NOT paired (prints each row), 2 = usage.
import sys
def rows(f):
    r={}
    for l in open(f,errors='replace'):
        if l.startswith('#') or not l.strip(): continue
        p=l.rstrip('\n').split('\t')
        if len(p)>=6: r.setdefault(p[1],[]).append(p)
    return r
if len(sys.argv)<3: sys.exit(2)
rot=rows(sys.argv[1]); heads=[rows(h) for h in sys.argv[2:]]
bad=0
for n,rl in rot.items():
    for r in rl:
        key=lambda p:(p[0],p[1],p[2])+tuple(p[4:7])
        ok=any(key(r)==key(h) for hd in heads for h in hd.get(n,[]))
        if not ok:
            bad+=1; print('UNPAIRED',n,'rot id',r[0],'head ids',sorted({h[0] for hd in heads for h in hd.get(n,[])}) or 'ROW-ABSENT')
sys.exit(1 if bad else 0)
