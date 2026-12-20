#!/usr/bin/env python3
# argchk.py HEAD_OUT ROT_OUT [NAME|-] [LEDGER]  (LEDGER: compare only the first k integer-register args, k = non-float chars of the row's sig; later registers hold harness residue that legitimately differs between fnfuzz_cov and fnfuzz_F344b)
# argchk.py HEAD_OUT ROT_OUT [NAME]  (fork H Dec 19): the trial 'args' fields of the AT/DT lines must be identical, per (function, trial, mode), between the head run and the rot/same control run for every function present in both (the rot ledger rotates only the rebuilt address). Prints N compared, M differ. exit 1 on any difference or if nothing was compared.
import sys,re
def load(f,name):
    d={}
    for l in open(f,errors='replace'):
        if l[:3] not in ('AT ','DT ','UN '): continue
        m=re.match(r'(AT|DT|UN)\s+(\S+)\s+trial (\d+) mode (\d+):.*\| args (.*)$',l.rstrip('\n'))
        if m and (not name or m.group(2)==name): d[(m.group(2),m.group(3),m.group(4))]=m.group(5).strip()
    return d
nm=sys.argv[3] if len(sys.argv)>3 and sys.argv[3]!='-' else None
K={}
if len(sys.argv)>4:
    for l in open(sys.argv[4],errors='replace'):
        p=l.rstrip('\n').split('\t')
        if not l.startswith('#') and len(p)>=6: K[p[1]]=len([c for c in p[5] if c not in 'df'])
h=load(sys.argv[1],nm); r=load(sys.argv[2],nm)
def cut(k,v):
    a=v.split(); 
    return ' '.join(a[:K[k[0]]]) if k[0] in K else v
if K: h={k:cut(k,v) for k,v in h.items()}; r={k:cut(k,v) for k,v in r.items()}
c=sum(1 for k in r if k in h); b=[k for k in r if k in h and h[k]!=r[k]]
print('argchk: %d trials compared, %d differ%s'%(c,len(b),(' e.g. '+str(b[0])) if b else ''))
sys.exit(1 if b or c==0 else 0)
