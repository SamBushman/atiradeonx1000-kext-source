#!/usr/bin/env python3
"""indep_n1b.py (n1 extended: on a line with st=6/14 on either side also mask dg and r3, because the arena digest at the moment of a SIGALRM/abort is timing dependent) (G, Dec 28): independent re-derivation of fill dependence from raw glpB srz shards. For each shard/side/row: compare fill variant F5,Ff,X05,X5f output lines against F0 (base) after n1 (st=6/14 -> st=X on that line) and n2; count RAW and NORMALISED differing lines per row. Prints every row with any normalised diff and a summary of raw-only (noise) rows."""
import sys,re,os,collections
def N(l):
    l=l.rstrip('\n')
    if re.search(r'st=(6|14)\b',l): l=re.sub(r'st=(6|14)\b','st=X',l)
    if 'st=X' in l: l=re.sub(r'dg=[0-9a-f]+','dg=X',l); l=re.sub(r'r3=[0-9a-f]{8}','r3=X',l)
    return l
def rows(f):
    d=collections.defaultdict(list)
    for l in open(f,errors='replace'):
        p=l.split()
        if len(p)>1 and p[0] in('AT','DT','ND','UD','UNINF'): d[p[1]].append(l)
        elif len(p)>1: d['_other'].append(l)
    return d
tot=collections.Counter(); out=[]
for sh in sorted(x for x in os.listdir('.') if x.startswith('srz_')):
  for side in ('head','stock'):
    base=rows('%s/%s_F0.out'%(sh,side))
    for v in ('F5','Ff','X05','X5f'):
      f='%s/%s_%s.out'%(sh,side,v)
      if not os.path.exists(f): print('MISSING',f); continue
      o=rows(f)
      for r in set(base)|set(o):
        if r=='_other': continue
        A=base.get(r,[]); B=o.get(r,[])
        raw=sum(1 for x,y in zip(A,B) if x!=y)+abs(len(A)-len(B))
        nm=sum(1 for x,y in zip(A,B) if N(x)!=N(y))+abs(len(A)-len(B))
        if raw: tot[(side,'raw')]+=1
        if nm: tot[(side,'norm')]+=1; out.append((sh,side,v,r,raw,nm,len(A),len(B)))
for x in out: print('NORM-DIFF',*x)
print(dict(tot))
