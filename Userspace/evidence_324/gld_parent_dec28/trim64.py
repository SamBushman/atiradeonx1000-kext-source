import sys,collections
sys.argv=['x','1','1']
src=open('multi_pick.py').read().split("random.seed")[0]
exec(src)
picks=[int(x,16) for x in open('mp_s21.txt').read().split('\n')[2].split()]
cov={p:run(p) for p in picks}
def count(ps):
    c=collections.Counter()
    for p in ps:
        for b in cov[p]: c[b]+=1
    return c
ps=list(picks)
while len(ps)>64:
    c=count(ps)
    # drop pick whose removal hurts least: minimize sum over its blocks of (c==2 penalty)
    best=min(ps,key=lambda p:sum(10 if c[b]<=2 else 1 for b in cov[p] if c[b]<=3))
    ps.remove(best)
c=count(ps)
print(len(ps),'min',min(c.values()),'blocks',len(c),'cnt<2:',[hex(b) for b in c if c[b]<2],file=sys.stderr)
print(' '.join(hex(p) for p in ps))
