#!/usr/bin/env python3
"""retchk.py LEDGER CORPUS [--fix OUT] : preflight for every fnfuzz run (fork H, Dec 19, coordinator ruling).
Refuses (exit 1) a ledger whose row is typed 'v' (last col) while the stock-code audit (ret_need.tsv) says r3 (need i) or only f1 (need d) is defined.
--fix OUT writes a retyped copy instead and exits 0. Rows absent from the table: warning only."""
import sys
led,corp=sys.argv[1:3]; fix=sys.argv[4] if len(sys.argv)>4 and sys.argv[3]=='--fix' else None
only=sys.argv[4] if len(sys.argv)>4 and sys.argv[3]=='--only' else None   # check just this function's row (per-row runners share one big ledger)
import os
T={}
tp=os.environ.get('RETNEED',os.path.join(os.path.dirname(os.path.abspath(__file__)),'ret_need.tsv'))
for l in open(tp):
    p=l.rstrip('\n').split('\t')
    if p[0].startswith('#') or len(p)<7: continue
    T[(p[0],p[1])]=p[6]
bad=[];miss=0;out=[]
for l in open(led):
    if l.startswith('#') or not l.strip(): out.append(l); continue
    p=l.rstrip('\n').split('\t')
    nm=p[1]
    if only and nm!=only: out.append(l); continue
    need=T.get((corp,nm))
    if need is None: miss+=1
    if len(p)>=7 and p[-1]=='v' and need in('i','d'):
        bad.append((nm,need)); p[-1]=need
    out.append('\t'.join(p)+'\n')
if fix: open(fix,'w').writelines(out); print('retchk: wrote',fix,'retyped',len(bad),'missing from table',miss); sys.exit(0)
if bad:
    print('retchk REFUSE: %d row(s) typed v but stock defines r3/f1 (corpus %s): %s'%(len(bad),corp,', '.join('%s->%s'%x for x in bad[:8]))); sys.exit(1)
print('retchk ok (%d rows not in table)'%miss)
