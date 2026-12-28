#!/usr/bin/env python3
# Mechanical v-exit audit v2 (fork G, Dec 27): ALL strict rows (state VERIFIED-DIFFERENTIAL), independent of run-ledger availability.
# For each row: stock CFG over the true extent (max(size, next stock fn)); exits other than blr: tail b out of extent (to another function), bctr, bc out of extent; local `b` inside extent = loop/epilogue label, ignored.
# ret types: set of ledger ret types for the row in every repo run ledger (corpus,name); 'NONE' when the credited runs' ledgers are not in the repo.
import sys,os,glob,bisect,collections,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN); md.detail=True
WT='/home/sam/g5logs/proof_ledger/wt/Userspace/'
IM={'GLEngine':'j137/GLEngine_stockcopy','GLDriver':'gld/stock_gld','libGL':'lgl/stock_libGL','GA':'stk/ga_ATIRadeonX1000GA','VA':'stk/va_ATIRadeonX1000VADriver','libGLProgrammability':'stk/libGLProgrammability.dylib'}
PL=collections.defaultdict(dict)
for l in open(WT+'PROOF_LEDGER.tsv'):
    p=l.rstrip('\n').split('\t')
    if l.startswith('#') or len(p)<10: continue
    PL[p[0]][p[1]]=p
RT=collections.defaultdict(lambda: collections.defaultdict(set))
for f in glob.glob(WT+'proof_inputs/runs/*/*ledger.tsv'):
    for l in open(f,errors='replace'):
        p=l.rstrip('\n').split('\t')
        if l.startswith('#') or len(p)<7: continue
        for c in PL:
            if p[1] in PL[c]: RT[c][p[1]].add(p[6])
out=[]
for c,img in IM.items():
    I=e.Img(img,0); A=sorted(set(int(p[2],16) for p in PL[c].values() if p[2].startswith('0x')))
    for n,p in PL[c].items():
        if p[5]!='VERIFIED-DIFFERENTIAL': continue
        a=int(p[2],16); s=int(p[3]); i=bisect.bisect_right(A,a); sz=max(s,(A[i]-a) if i<len(A) else s)
        try: b=bytes(I.mem[a:a+sz])
        except Exception: out.append((c,n,hex(a),'NOIMG','','')); continue
        ex=[]
        for ins in md.disasm(b,a):
            m=ins.mnemonic
            if m=='bctr': ex.append('%x bctr'%ins.address)
            elif m in('b','ba'):
                t=int(ins.op_str,16)
                if not(a<=t<a+sz): ex.append('%x b %x'%(ins.address,t))
            elif m.startswith('b') and m not in('bl','bla','blr','blrl','bctrl','bdnzl','bdzl') and ins.op_str:
                tok=ins.op_str.split(',')[-1].strip()
                try:
                    t=int(tok,16)
                    if not(a<=t<a+sz) and m not in ('blr',): ex.append('%x %s %x'%(ins.address,m,t))
                except ValueError: pass
        if not ex: continue
        rts=RT[c].get(n,set())
        out.append((c,n,hex(a),'EXIT',','.join(sorted(rts)) or 'NONE',';'.join(ex[:3])))
for o in out: print('\t'.join(o))
