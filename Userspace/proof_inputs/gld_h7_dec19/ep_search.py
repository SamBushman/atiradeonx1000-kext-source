import random,sys,pickle,time
from ep2 import *
SC,VE,MA,AT,UN,CN=0x87be,0x87bf,0x87c0,0x87c1,0x87c2,0x87c3
REGS=[0x610e,0x60a1,0x6110,0x6111,0x879a,0x8730,0x8740,0x879b,0x879c,0x879d,0x87a0,0x87a4,0x87a5,0x87bd,0x872e,0x872c,0x8780,0x8782]
def rrec(R,nsym):
    r={}
    r[0]=R.randint(0x8782,0x87a2)
    r[4]=R.choice([1,1,1,0,2]); r[8]=R.choice(REGS)
    for o in (0xc,0x10,0x14,0x18): 
        if R.random()<.6: r[o]=1
    for k,(ko,io) in enumerate(((0x20,0x24),(0x3c,0x40),(0x58,0x5c))):
        c=R.random()
        if c<.55 and nsym: r[ko]=2; r[io]=R.randrange(nsym)
        elif c<.8: r[ko]=1; r[io]=R.choice(REGS)
    return r
def rsym(R):
    y={}
    y[0x24]=R.choice([SC,VE,MA,VE,MA,0x1234]); y[0x28]=R.choice([UN,UN,UN,AT,CN]); 
    if R.random()<.25: y[0x30]=R.randint(1,3)
    if R.random()<.4: y[0x34]=R.randint(1,3)
    if R.random()<.3: y[0x44]=0x01000000
    if R.random()<.15: y[0x3c]=0x01000000   # +0x3d done byte
    if R.random()<.5: y[0x24+0x0]=y[0x24]
    return y
def rvar(R):
    ns=R.randint(0,4); nr=R.randint(1,5)
    v=dict(recs=[rrec(R,ns) for _ in range(nr)],syms=[rsym(R) for _ in range(ns)])
    v['flags']=R.choice([0,0x80,0x40,0xc0,0x800,0x400,0xc00,0x1000,0x1000000,0x1000c00,0x1000cc0,0xcc0|0x1000000])|(R.choice([0,0x80,0x40,0x800,0x400,0x1000000])if R.random()<.5 else 0)
    v['nslots']=R.choice([0,0,4,8,16]); v['used']=tuple(i for i in range(16) if R.random()<R.choice([0,.3,.8,1]))
    sh={}
    for o in (0x6f,0x70,0x71,0x72,0x73,0x74,0x75,0x76,0x77,0x78,0x79,0x7a,0x7b,0x6c):
        if R.random()<.25: sh[o&~3]=sh.get(o&~3,0)|(0x01000000>>(8*(o&3)))
    v['sh']=sh
    v['ctx']={0x11d0:(R.randint(0,7)<<16)|(R.randint(0,7)<<8)}
    v['ps']={0x2b8:0x1234} if R.random()<.3 else {}
    return v
if __name__=='__main__':
    seed=int(sys.argv[1]); n=int(sys.argv[2]); R=random.Random(seed); res=[]; t=time.time()
    for i in range(n):
        v=rvar(R)
        try: r,ret,c=cov(v)
        except Exception as e: continue
        res.append((v,c,r[:30]))
    pickle.dump(res,open(S+'ep_res_%d.pkl'%seed,'wb'))
    allc=set().union(*[c for v,c,r in res]); print(len(res),time.time()-t,len(allc),len(allc&U))
    import collections; print(collections.Counter(r.split('(')[0] for v,c,r in res))
