#!/usr/bin/env python3
# Audit credited (VERIFIED-DIFFERENTIAL) rows typed v in a run ledger cited by the row: stock exits that are not a plain blr (tail b / bctr / bc out of extent) => r3/f1 return comes from a callee/target and was not compared.
import sys,os,re,glob,bisect,collections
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
runs=collections.defaultdict(lambda: collections.defaultdict(list))   # corpus->name->[(run,ret)]
for d in glob.glob(WT+'proof_inputs/runs/*/'):
    r=os.path.basename(d.rstrip('/'))
    for f in glob.glob(d+'*_ledger.tsv'):
        for l in open(f,errors='replace'):
            p=l.rstrip('\n').split('\t')
            if l.startswith('#') or len(p)<7: continue
            for c in PL:
                if p[1] in PL[c] and r in ' '.join(PL[c][p[1]][6:10]): runs[c][p[1]].append((r,p[6]))
out=[]
for c,img in IM.items():
    I=e.Img(img,0); A=sorted(set(int(p[2],16) for p in PL[c].values() if p[2].startswith('0x')))
    for n,p in PL[c].items():
        if p[5]!='VERIFIED-DIFFERENTIAL': continue
        rs=runs[c].get(n,[])
        if not rs or not any(rt=='v' for _,rt in rs): continue
        a=int(p[2],16); s=int(p[3]); i=bisect.bisect_right(A,a); sz=max(s,(A[i]-a) if i<len(A) else s)
        try: b=bytes(I.mem[a:a+sz])
        except Exception: out.append((c,n,hex(a),'NOIMG','','')); continue
        ex=[]; blr=0
        for ins in md.disasm(b,a):
            m=ins.mnemonic
            if m=='blr': blr+=1
            elif m=='bctr': ex.append('%x bctr'%ins.address)
            elif m in('b','ba'):
                t=int(ins.op_str,16)
                if not(a<=t<a+sz): ex.append('%x b %x'%(ins.address,t))
        kind='TAIL/BCTR' if ex else ('noblr' if not blr else 'blr-only')
        out.append((c,n,hex(a),kind,','.join(sorted(set(rt for _,rt in rs))),';'.join(ex[:4])))
for o in out: print('\t'.join(o))
