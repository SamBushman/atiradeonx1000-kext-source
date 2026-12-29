#!/usr/bin/env python3
"""gcover.py (G, Dec 28): greedy argument-tuple cover for GLEngine leaf helper rows.  Runs the STOCK function raw in unicorn (stock GLEngine image, arg0 = ctx pointer when --ctx), many candidate tuples, records which true-extent block leaders are hit, greedy set cover -> minimal list of tuples; prints them as graph-spec alternatives.  Emulator = prediction aid only (native run is the credit).
usage: gcover.py ID NARGS CTXARG(0/1) [--n 30000]   (ledger id from ledger_retype38.tsv, leaf7_blocks_all.tsv here)"""
import sys,random,struct,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from unicorn import *
from unicorn.ppc_const import *
from capstone import *
ID=sys.argv[1]; NARG=int(sys.argv[2]); CTX=int(sys.argv[3]); N=int(sys.argv[sys.argv.index('--n')+1]) if '--n' in sys.argv else 30000
led=[l.rstrip('\n').split('\t') for l in open('/home/sam/g5logs/g181/wt_fix/Userspace/evidence_324/gle_retype38_dec28/ledger_retype38.tsv') if not l.startswith('#')]
row=[r for r in led if r[0]==ID][0]; SA=int(row[2],16); SZ=int(row[4]); NAME=row[1]
leaders=[int(x,16) for x in [l.split('\t')[1] for l in open('leaf7_blocks_all.tsv') if l.startswith(ID+'\t')][0].strip().split(',')]
I=e.Img('/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy',0); mem=bytes(I.mem); size=(len(mem)+0xfff)&~0xfff
mu=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN); mu.mem_map(0,size); mu.mem_write(0,mem)
mu.mem_map(0x7f000000,0x10000); mu.mem_map(0x60000000,0x1000); CB=0x50000000; mu.mem_map(CB,0x40000)
vis=set(); mu.hook_add(UC_HOOK_CODE,lambda uc,a,s,u:vis.add(a))
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
# harvest constants from the function body
C=set([0,1,2,3,4,5,6,7,8,0x10,0x20,0xff,0x1700,0x1701])
for p in range(SA,SA+SZ,4):
    for i in md.disasm(mem[p:p+4],p):
        for m in re.finditer(r'(-?0x[0-9a-f]+|-?\d+)\s*$',i.op_str):
            try: v=int(m.group(1),0)
            except: continue
            if i.mnemonic in('cmpwi','cmplwi','li','xori','ori','addi','addis','andi.','subfic','cmpw'):
                for d in (-1,0,1): C.add((v+d)&0xffffffff)
                if i.mnemonic=='addis': C.add(((v<<16))&0xffffffff)
# enum-style neighbours: ori after li gives 0x80xx; pair li/ori
ins=[]
for p in range(SA,SA+SZ,4):
    for i in md.disasm(mem[p:p+4],p): ins.append((p,i))
for k in range(len(ins)-1):
    a,b=ins[k][1],ins[k+1][1]
    if a.mnemonic=='li' and b.mnemonic in('ori','addi') and a.op_str.split(',')[0]==b.op_str.split(',')[0]:
        try: v=(int(a.op_str.split(',')[1],0)<<0)|int(b.op_str.split(',')[2],0); C.add(v&0xffffffff); C.add((v+1)&0xffffffff); C.add((v-1)&0xffffffff)
        except: pass
# addis -1 ; addi X patterns: value = 0x10000 + (-X)
for k in range(len(ins)-1):
    a,b=ins[k][1],ins[k+1][1]
    if a.mnemonic=='addis' and b.mnemonic=='addi':
        try:
            hi=int(a.op_str.split(',')[2],0)<<16; lo=int(b.op_str.split(',')[2],0)
            v=(-(hi+lo))&0xffffffff
            for d in range(-1,14): C.add((v+d)&0xffffffff)
        except: pass
C=sorted(C); print(NAME,'constants',len(C),file=sys.stderr)
random.seed(7)
def run(args,ctxvar):
    mu.mem_write(CB,bytes(random.getrandbits(8)&0x3f for _ in range(0x2000)) if False else ctxbase)
    for off,v in ctxvar.items(): mu.mem_write(CB+off,struct.pack('>I',v))
    vis.clear(); 
    for k,a in enumerate(args): mu.reg_write(UC_PPC_REG_3+k,a)
    if CTX: mu.reg_write(UC_PPC_REG_3,CB)
    mu.reg_write(UC_PPC_REG_1,0x7f008000); mu.reg_write(UC_PPC_REG_LR,0x60000000)
    try: mu.emu_start(SA,0x60000000,count=3000)
    except UcError: pass
    return frozenset(a for a in vis if a in L)
L=set(leaders)
ctxbase=bytes(0x2000)
CTXFIELDS=[0x53d4,0x468c,0x7574,0x4a10] if CTX else []
best={}  # leaders-set -> (args,ctxvar)
for n in range(N):
    args=[random.choice(C) for _ in range(NARG)]
    cv={}
    if CTX:
        # ctx fields chosen from small sets; 0x7574 error latch 0 or nonzero; others small ints
        for f in CTXFIELDS: cv[f]=random.choice([0,1,2,3,4,5,6,7,8,0x501,0x8000,0xffff])
        for f in range(0x2000//4*4): pass
    hit=run(args,cv)
    key=hit
    if key not in best: best[key]=(args,cv)
# greedy cover
need=set(leaders); chosen=[]
cand=list(best.items())
while True:
    cand.sort(key=lambda kv:-len(kv[0]&need))
    if not cand or not (cand[0][0]&need): break
    k,(a,c)=cand[0]; chosen.append((a,c,len(k&need))); need-=k
total=set()
for k in best: total|=k
print('ID',ID,NAME,'leaders',len(leaders),'reachable by search',len(total),'unreached',sorted(hex(x) for x in set(leaders)-total),'chosen',len(chosen))
for a,c,g in chosen: print(' ',[hex(x) for x in a],{hex(k):hex(v) for k,v in c.items()},'+%d'%g)
import json; json.dump([(a,c) for a,c,g in chosen],open('cover_%s.json'%ID,'w'))
