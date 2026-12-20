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
OUTONLY={'FNFUZZ_LISTDIFFS','FNFUZZ_TRIALLOG_EVERY','FNFUZZ_TRIALLOG','FNFUZZ_COVBLOCKS','FNFUZZ_COVOUT','FNFUZZ_VERBOSE'}
if len(sys.argv)==4 and sys.argv[1]=='--env':
    # pairchk.py --env HEAD_ENV_FILE ROT_ENV_FILE: each file holds the run's FNFUZZ_* assignments (whitespace separated NAME=value); output-only knobs are ignored; any other difference (incl. a var set on one side only) = UNPAIRED
    def ev(f):
        import re
        return {m.group(1):m.group(2) for m in re.finditer(r'(FNFUZZ_[A-Z0-9_]+)=(\S+)',open(f).read()) if m.group(1) not in OUTONLY}
    a,b=ev(sys.argv[2]),ev(sys.argv[3]); d=[k for k in sorted(set(a)|set(b)) if a.get(k)!=b.get(k)]
    for k in d: print('ENV-UNPAIRED',k,'head',a.get(k),'rot',b.get(k))
    print('pairchk env: %d vars compared, %d differ'%(len(set(a)|set(b)),len(d))); sys.exit(1 if d else 0)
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
