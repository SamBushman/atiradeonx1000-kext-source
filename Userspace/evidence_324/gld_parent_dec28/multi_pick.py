import sys,random,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from unicorn import *
from unicorn.ppc_const import *
I=e.Img('/home/sam/g5logs/g181/emu/gld/stock_gld',0); mem=bytes(I.mem)
mu=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN); size=(len(mem)+0xfff)&~0xfff
mu.mem_map(0,size); mu.mem_write(0,mem); mu.mem_map(0x7f000000,0x10000); mu.mem_map(0x70000000,0x1000); mu.mem_map(0x60000000,0x1000)
vis=set(); mu.hook_add(UC_HOOK_CODE,lambda uc,a,s,u:vis.add(a))
leaders=[int(x,16) for x in open('blocks_parent_pair.tsv').read().split('\n')[0].split('\t')[1].split(',')] if False else None
for l in open('blocks_parent_pair.tsv'):
    f=l.rstrip('\n').split('\t')
    if f[0]=='43001': leaders=[int(x,16) for x in f[1].split(',')]
L=set(leaders)
def run(r3):
    vis.clear(); mu.reg_write(UC_PPC_REG_1,0x7f008000); mu.reg_write(UC_PPC_REG_3,r3); mu.reg_write(UC_PPC_REG_4,0x1234)
    mu.reg_write(UC_PPC_REG_5,0x70000000); mu.reg_write(UC_PPC_REG_6,0x70000100); mu.reg_write(UC_PPC_REG_LR,0x60000000)
    try: mu.emu_start(0x96b0,0x60000000,count=400)
    except UcError: return None
    return frozenset(vis&L)
random.seed(int(sys.argv[1]))
cand={}
for i in range(150000):
    r3=random.getrandbits(32)
    b=run(r3)
    if b: cand[r3]=b
# add structured: idx(bits16-20) x low16
for idx in range(0x20):
    for low in range(0,0x40):
        r3=(idx<<16)|low|random.choice([0,0x100,0x2000,0x4000,0xc000]) 
        b=run(r3)
        if b: cand[r3]=b
cnt={b:0 for b in L}
for r,b in cand.items():
    for x in b: cnt[x]+=1
allb=set().union(*cand.values()); print('reachable',len(allb),'of',len(L),'missing',sorted(hex(x) for x in L-allb))
K=int(sys.argv[2]); need={b:K for b in allb}; picks=[]
while any(v>0 for v in need.values()):
    best=max(cand,key=lambda r:sum(1 for x in cand[r] if need[x]>0)+random.random()*0.1)
    g=sum(1 for x in cand[best] if need[x]>0)
    if g==0: break
    picks.append(best)
    for x in cand[best]: need[x]-=1
    del cand[best]
print(len(picks),'picks; unmet',[hex(b) for b,v in need.items() if v>0])
print(' '.join(hex(p) for p in picks))
