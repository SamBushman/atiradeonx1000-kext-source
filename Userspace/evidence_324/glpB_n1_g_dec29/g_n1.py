#!/usr/bin/env python3
"""G independent glpB fill-dependence recheck. Keyed by (name,trial,mode,occurrence), per half (stock/second), not by line index.
A fill change in a half is TIMING if either F0 or fill status in that half is in {6,10,11,14,31}; else REAL (st both normal, digest/r3 differs)."""
import re,sys,os,collections
R=re.compile(r'^AT (\S+)\s+trial (\d+) mode (\d+): stock st=(\d+) r3=(\w+) dg=(\w+) \| (?:rebuilt|copy|stockcopy|\S+) st=(\d+) r3=(\w+) dg=(\w+)')
TIM={6,10,11,14,31}
def load(p):
    d={};occ=collections.Counter();bad=0
    for l in open(p,errors='replace'):
        if not l.startswith('AT '): continue
        m=R.match(l)
        if not m: bad+=1; continue
        k=(m.group(1),int(m.group(2)),int(m.group(3)));occ[k]+=1;k=k+(occ[k],)
        d[k]=((int(m.group(4)),m.group(5),m.group(6)),(int(m.group(7)),m.group(8),m.group(9)))
    return d,bad
base=sys.argv[1]; out=collections.defaultdict(lambda:collections.defaultdict(set))
for sh in sorted(os.listdir(base)):
    if not os.path.exists(f'{base}/{sh}/head_F0.out'): continue
    for leg in ('head','stock'):
        f0,b0=load(f'{base}/{sh}/{leg}_F0.out')
        if b0: print(sh,leg,'F0 unparsed AT lines',b0)
        for fill in ('F5','Ff','X05','X5f'):
            fx,b1=load(f'{base}/{sh}/{leg}_{fill}.out')
            if b1: print(sh,leg,fill,'unparsed',b1)
            only=set(f0)^set(fx)
            for k in only: out[(sh,leg)][k[0]].add(('KEYSET',fill,k[1]))
            for k in set(f0)&set(fx):
                for half,(a,b) in enumerate(zip(f0[k],fx[k])):
                    if a!=b:
                        t=(a[0] in TIM or b[0] in TIM)
                        out[(sh,leg)][k[0]].add((('stockhalf','otherhalf')[half],'TIMING' if t else 'REAL',fill,k[1]))
for (sh,leg),rows in out.items():
    for n,s in sorted(rows.items()):
        real=sorted(x for x in s if len(x)==4 and x[1]=='REAL'); tim=[x for x in s if len(x)==4 and x[1]=='TIMING']; ks=[x for x in s if x[0]=='KEYSET']
        print(sh,leg,n,'REAL',[(x[0],x[2],x[3]) for x in real][:6],'nREAL',len(real),'nTIMING',len(tim),'keyset',len(ks))
