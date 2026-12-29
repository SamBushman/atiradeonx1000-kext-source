#!/usr/bin/env python3
"""gen_nullalts.py IN_SPEC OUT_SPEC [ROW_REGEX]  (G Dec 28): for every `func` block of the auto spec, add alternatives in which a subset of the `ptr OFF TYPE` fields of its argument type graph are NULL (`pick OFF 0`), so the `if (p == 0)` arms of linked-structure code are reachable.
Types of one row share the prefix A<n>_ ; copies get a suffix _N<k>. At most 16 alternatives per function (native alt[16] cap): all-ptr + up to 15 subsets (all singles, then pairs/random)."""
import sys,re,random,itertools
random.seed(3)
src=open(sys.argv[1]).read().split('\n'); rx=re.compile(sys.argv[3]) if len(sys.argv)>3 else None
blocks=[];cur=None
for ln in src:
    if ln.startswith(('type ','func ')):
        cur=[ln]; blocks.append(cur)
    elif cur is not None and ln.startswith(' '): cur.append(ln)
    elif cur is not None and ln.strip()=='' : pass
    else:
        blocks.append([ln]); cur=None
types={}; out=[]
def tname(b): return b[0].split()[1]
res=[]
pending=[]   # types defined since last func
for b in blocks:
    if b[0].startswith('type '):
        types[tname(b)]=b; pending.append(tname(b)); res.append(b)
    elif b[0].startswith('func '):
        res.append(b)
        name=b[0].split()[1]
        if rx and not rx.search(name): pending=[]; continue
        # collect argument-reachable types
        argt=[l.split()[3] for l in b[1:] if l.split()[0]=='arg' and l.split()[2]=='ptr']
        reach=[];work=list(argt)
        while work:
            t=work.pop()
            if t in reach or t not in types: continue
            reach.append(t)
            for l in types[t][1:]:
                m=re.match(r'\s+ptr\s+(\S+)\s+(\S+)',l)
                if m: work.append(m.group(2))
        pf=[(t,i) for t in reach for i,l in enumerate(types[t][1:],1) if re.match(r'\s+ptr\s',l)]
        subs=[()]+[(k,) for k in range(len(pf))]
        if len(pf)>1:
            pairs=list(itertools.combinations(range(len(pf)),2)); random.shuffle(pairs); subs+=pairs
        subs=subs[:16]
        for si,sub in enumerate(subs[1:],1):
            nulls={pf[k] for k in sub}
            # copy every reachable type with suffix, nulling the chosen ptr lines
            for t in reversed(reach):
                nb=[types[t][0].replace(t,t+'_N%d'%si,1)]
                for i,l in enumerate(types[t][1:],1):
                    m=re.match(r'(\s+)ptr\s+(\S+)\s+(\S+)(.*)',l)
                    if m:
                        if (t,i) in nulls: nb.append('%spick %s 0'%(m.group(1),m.group(2)))
                        else:
                            tt=m.group(3); nb.append('%sptr %s %s%s'%(m.group(1),m.group(2),tt+'_N%d'%si if tt in reach else tt,m.group(4)))
                    else: nb.append(l)
                res.append(nb)
            nf=[b[0]]
            for l in b[1:]:
                p=l.split()
                if p[0]=='arg' and p[2]=='ptr' and p[3] in reach: nf.append('  arg %s ptr %s'%(p[1],p[3]+'_N%d'%si))
                else: nf.append(l)
            res.append(nf)
        pending=[]
open(sys.argv[2],'w').write('\n'.join('\n'.join(b) for b in res)+'\n')
