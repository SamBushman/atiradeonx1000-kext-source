#!/usr/bin/env python3
"""poolest.py SPEC: expected object-pool bytes per func (Monte-Carlo over ptr percentages; share = once per trial). Reports rows whose mean/p95 exceeds 0x15000/ARENA."""
import re,sys,random
s=open(sys.argv[1]).read(); N=int(sys.argv[2]) if len(sys.argv)>2 else 200
T={};cur=None
for l in s.split('\n'):
    m=re.match(r'type (\w+) (0x[0-9a-f]+|\d+)( share)?',l)
    if m: cur=m.group(1);T[cur]=[int(m.group(2),0),bool(m.group(3)),[]];continue
    m=re.match(r'\s+(?:ptr|fnqp|padd)\s+\S+\s+(\w+)(?:\s+(\d+))?',l)
    if m and cur and m.group(1) in T or (m and cur and m.group(1).startswith('FM_')): T[cur][2].append((m.group(1),int(m.group(2) or 100)))
    if l.startswith('func '): break
R=random.Random(1)
def build(t,sh,seen_cnt):
    sz,share,ch=T[t]
    if share:
        if t in sh: return 0
        sh.add(t)
    tot=sz
    for c,p in ch:
        if c in T and R.randrange(100)<p: tot+=build(c,sh,seen_cnt)
    return tot
res=[]
for f in re.split(r'(?m)^(?=func )',s)[1:]:
    n=f.split()[1]; args=re.findall(r'arg \d+ ptr (\w+)',f); xs=[]
    for _ in range(N):
        sh=set(); tot=0
        for a in args:
            if a in T: tot+=build(a,sh,0)
        xs.append(tot)
    xs.sort(); res.append((n,sum(xs)//N,xs[int(N*.95)],xs[-1]))
lim=int(sys.argv[3],0) if len(sys.argv)>3 else 160*1024
bad=[r for r in res if r[2]>lim]
print(len(res),'funcs; p95>%d:'%lim,len(bad))
for r in sorted(bad,key=lambda r:-r[2])[:12]: print(r)
print('max p95',max(r[2] for r in res))
