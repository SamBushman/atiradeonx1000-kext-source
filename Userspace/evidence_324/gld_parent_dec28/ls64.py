import sys,collections,random
sys.argv=['x','5','1']
exec(open('multi_pick.py').read().split("random.seed")[0])
random.seed(5)
pool={}
for i in range(120000):
    r3=random.getrandbits(32); b=run(r3)
    if b: pool[r3]=b
for idx in range(0x20):
    for low in range(0,0x40):
        r3=(idx<<16)|low|random.choice([0,0x100,0x2000,0x4000,0xc000]); b=run(r3)
        if b: pool[r3]=b
keys=list(pool); allb=set().union(*pool.values())
def score(ps):
    c=collections.Counter()
    for p in ps:
        for b in pool[p]: c[b]+=1
    m=[c[b] for b in allb]
    return (min(m), -sum(1 for x in m if x==min(m)), sum(min(x,4) for x in m))
ps=[int(x,16) for x in open('picks64.txt').read().split()]
for p in ps: pool.setdefault(p,run(p))
keys=list(pool); best=score(ps)
for it in range(40000):
    i=random.randrange(64); new=random.choice(keys)
    if new in ps: continue
    q=ps[:]; q[i]=new; s=score(q)
    if s>=best: ps,best=q,s
print(len(ps),best,file=sys.stderr)
print(' '.join(hex(p) for p in ps))
