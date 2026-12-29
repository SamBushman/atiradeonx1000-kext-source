import sys,random,json,re,collections
exec(open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gld_loops_dec28/cov_picker.py').read().split("random.seed(1)")[0])
BUF=0x70000000
mu.mem_map(BUF,0x4000)
reads=set()
def hk(uc,acc,addr,sz,val,u):
    if BUF<=addr<BUF+0x1000: reads.add(addr-BUF)
mu.hook_add(UC_HOOK_MEM_READ,hk)
random.seed(2); res={}
for row,miss in gap.items():
    sig=led[row][5]
    if 'p' not in sig or sig.count('p')!=1 or set(sig)-set('ip'): continue
    a=int(led[row][2],16); sz=int(led[row][4]); L=set(leaders[row]); n=len(sig); pi=sig.index('p')
    P=harvest(a,sz)
    def go(args,buf):
        vis.clear(); reads.clear(); mu.mem_write(BUF,buf)
        mu.reg_write(UC_PPC_REG_1,0x7f008000)
        for i,v in enumerate(args): mu.reg_write(UC_PPC_REG_3+i,v)
        mu.reg_write(UC_PPC_REG_LR,0x60000000)
        try: mu.emu_start(a,0x60000000,count=3000)
        except UcError: return None
        return set(vis&L),set(reads)
    rd=set()
    for t in range(300):
        args=[BUF if i==pi else random.choice(P) for i in range(n)]
        r=go(args,bytes(random.getrandbits(8) for _ in range(0x1000)))
        if r: rd|=r[1]
    words=sorted(o&~3 for o in rd)[:48]; words=sorted(set(words))
    cand={}
    for t in range(15000):
        args=tuple(BUF if i==pi else random.choice(P) for i in range(n))
        buf=bytearray(random.getrandbits(8) for _ in range(0x1000)) if False else bytearray(0x1000)
        vals={}
        for o in words:
            v=random.choice(P) if random.random()<0.9 else 0; vals[o]=v; buf[o:o+4]=v.to_bytes(4,'big')
        r=go(args,bytes(buf))
        if r: cand[(args,tuple(sorted(vals.items())))]=frozenset(r[0])
    allb=set().union(*cand.values()) if cand else set()
    need=set(allb); picks=[]
    while need:
        best=max(cand,key=lambda k:len(cand[k]&need)); g=cand[best]&need
        if not g: break
        picks.append(best); need-=g
    ints=[sorted({p[0][i] for p in picks}) for i in range(n)]
    fld={o:sorted({dict(p[1])[o] for p in picks}) for o in words}
    res[row]=dict(sig=sig,reach=len(allb),total=len(L),pi=pi,ints=ints,fld={str(k):v for k,v in fld.items()},size=max(0x40,((max(words)+4+15)&~15) if words else 0x40))
    print(row,'reach %d/%d'%(len(allb),len(L)),'words',len(words),'tuples',len(picks),flush=True)
json.dump(res,open('cov_picks_p.json','w'))
