import sys,random,struct,re,collections
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from unicorn import *
from unicorn.ppc_const import *
from capstone import *
I=e.Img('/home/sam/g5logs/g181/emu/gld/stock_gld',0); mem=bytes(I.mem)
size=(len(mem)+0xfff)&~0xfff
mu=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN)
mu.mem_map(0,size); mu.mem_write(0,mem); mu.mem_map(0x7f000000,0x10000); mu.mem_map(0x60000000,0x1000)
vis=set(); mu.hook_add(UC_HOOK_CODE,lambda uc,a,s,u:vis.add(a))
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
D='/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gld_loops_dec28/'
gap=[l.split('\t') for l in open('/home/sam/g5logs/g181/emu/sd_out/gldloops2/table.tsv')][1:]
gap={x[0]:x[10].split(',') for x in gap if x[1]=='COVERAGE-GAP'}
led={l.split('\t')[1]:l.rstrip('\n').split('\t') for l in open(D+'ledger_gld_loops.tsv') if not l.startswith('#')}
leaders={}
for l in open('/home/sam/g5logs/g181/emu/sd_out/gldloops2/lead_s.tsv'):
    p=l.rstrip('\n').split('\t'); leaders[p[1]]=[int(x,16) for x in p[4].split(',')]
def harvest(a,sz):
    vals=set()
    for i in md.disasm(mem[a:a+sz],a):
        for m in re.findall(r'-?0x[0-9a-f]+|-?\d+',i.op_str.split(',')[-1] if i.mnemonic in('cmpwi','cmplwi','addi','andi.','ori','subfic','li','cmpw') else ''):
            try: v=int(m,0)
            except: continue
            vals.add(v&0xffffffff)
        if i.mnemonic in('rlwinm','rlwimi','rlwnm'):
            ops=i.op_str.split(',')
            try:
                sh,mb,me=[int(x,0) for x in ops[-3:]]
                mask=0
                for b in range(32):
                    if (mb<=me and mb<=b<=me) or (mb>me and (b>=mb or b<=me)): mask|=1<<(31-b)
                vals.add(mask); vals.add((1<<((32-sh)%32))&0xffffffff)
            except: pass
    P={0,1,2,3,4,5,8,0xffffffff}
    for v in vals:
        for d in (-1,0,1): P.add((v+d)&0xffffffff)
        P.add((v<<16)&0xffffffff); P.add(v>>16)
    for k in range(0,34): P.add(k)
    for k in range(32): P.add(1<<k)
    return sorted(P)
def run(a,args):
    vis.clear(); mu.reg_write(UC_PPC_REG_1,0x7f008000)
    for i,v in enumerate(args): mu.reg_write(UC_PPC_REG_3+i,v)
    mu.reg_write(UC_PPC_REG_LR,0x60000000)
    try: mu.emu_start(a,0x60000000,count=3000)
    except UcError: return None
    return set(vis)
random.seed(1); out={}
for row,miss in gap.items():
    sig=led[row][5]
    if set(sig)-set('i'): print(row,'skip pointer sig',sig); continue
    a=int(led[row][2],16); sz=int(led[row][4]); L=set(leaders[row]); n=len(sig)
    P=harvest(a,sz); cand={}
    for t in range(20000):
        args=tuple(random.choice(P) if random.random()<0.9 else random.getrandbits(32) for _ in range(n))
        b=run(a,args)
        if b is not None: cand[args]=frozenset(b&L)
    allb=set().union(*cand.values()) if cand else set()
    need=set(allb); picks=[]
    while need:
        best=max(cand,key=lambda k:len(cand[k]&need)); g=cand[best]&need
        if not g: break
        picks.append(best); need-=g; 
    pl=[sorted({p[i] for p in picks}) for i in range(n)]
    out[row]=(len(allb),len(L),pl)
    print(row,'reachable %d/%d'%(len(allb),len(L)),'unreached',sorted(hex(x) for x in L-allb)[:6],'tuples',len(picks),flush=True)
import json; json.dump({k:v for k,v in out.items()},open(D+'cov_picks.json','w'))
