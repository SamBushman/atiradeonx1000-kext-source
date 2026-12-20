#!/usr/bin/env python3
"""gen_ep.py: extvsPrepareHardwareProgram (stock 5f810, 9624 bytes) graph spec generator (fork F, Dec 19). Object model decoded from the source of the function and of extvsAssignVertexInputs:
shader: *shader -> array of program slots (index ctx+0x118c) -> word -> programState; shader+0x14 = record count, +0x18 -> instruction records (0x74 each: +4 kind (1 = register ref), +8 register id, +0x20/+0x3c operand kinds (2 = symbol), +0x24/+0x40 symbol index),
shader+0x20 -> symbol table (0x54 each: +0x24 data type 0x87be scalar / 0x87bf vector / 0x87c0 matrix, +0x28 class 0x87c1 attribute / 0x87c2 uniform, +0x30 parent, +0x34 member count, +0x3d done, +0x44/+0x48 bound input kind), shader+0x24 -> hw input slot array (0x28 each).
programState: +0x24 hw input slots, +0x54 slot array (0x28 each, byte +0x10 = used), +0x58 slot count. ctx: +0xc / +0x10 allocation callbacks (fnqp), +0x18 free, +0x1344 copy, +0x118c program index, +0x44 flags."""
import sys
def variant(tag,recs,syms,nslots=0,used=(),ctxflags=0,shflags=None):
    s='_'+tag; o=[]
    o+=['type EPSLOTS%s 0x800'%s]+['  set 0x%x 0x01000000'%(0x10+0x28*i) for i in used]
    o+=['type EPST%s 0x800'%s,'  ptr 0x24 EPARR','  ptr 0x54 EPSLOTS%s'%s,'  set 0x58 %d'%nslots]
    o+=['type EPHW%s 0x40'%s,'  ptr 0x0 EPST%s'%s,'type EPPA%s 0x40'%s,'  ptr 0x0 EPHW%s'%s]
    o+=['type EPRECS%s 0x800'%s]
    for i,r in enumerate(recs):
        b=0x74*i; kind,dst,op1,op2=r
        o+=['  set 0x%x %d'%(b+4,kind),'  set 0x%x 0x%x'%(b+8,dst)]
        if op1 is not None: o+=['  set 0x%x 2'%(b+0x20),'  set 0x%x %d'%(b+0x24,op1)]
        if op2 is not None: o+=['  set 0x%x 2'%(b+0x3c),'  set 0x%x %d'%(b+0x40,op2)]
    o+=['type EPSYMS%s 0x800'%s]
    for i,y in enumerate(syms):
        b=0x54*i; dt,cl,dep,cnt,f44,f48=y
        o+=['  set 0x%x 0x%x'%(b+0x24,dt),'  set 0x%x 0x%x'%(b+0x28,cl),'  set 0x%x %d'%(b+0x30,dep),'  set 0x%x %d'%(b+0x34,cnt),'  set 0x%x 0x%x'%(b+0x44,f44<<24),'  set 0x%x %d'%(b+0x48,f48)]
    o+=['type EPSH%s 0x800'%s,'  ptr 0x0 EPPA%s'%s,'  ptr 0x24 EPARR','  set 0x14 %d'%len(recs),'  ptr 0x18 EPRECS%s'%s,'  ptr 0x20 EPSYMS%s'%s]
    for off,v in (shflags or {}).items(): o.append('  set 0x%x 0x%x'%(off,v))
    o+=['type EPCTX%s 0x3000'%s,'  fnqp 0xc 0 EPBUF','  fnqp 0x10 1 EPBUF2','  fnq 0x18 8 0','  fnq 0x1344 9 0','  set 0x44 0x%x'%ctxflags]
    f=['func extvsPrepareHardwareProgram','  arg 0 ptr EPCTX%s'%s,'  arg 1 ptr EPSH%s'%s]
    return o,f
def gen(vs):
    hdr=['type EPBUF 0x400','type EPBUF2 0x2000','type EPARR 0x400']
    t=[];f=[]
    for k,v in enumerate(vs):
        a,b=variant('v%d'%k,**v); t+=a; f+=b
    return '\n'.join(hdr+t+f)+'\n'
SC=0x87be;VE=0x87bf;MA=0x87c0;AT=0x87c1;UN=0x87c2
V=[dict(recs=[],syms=[]),
   dict(recs=[(1,0x610e,None,None),(1,0x60a1,None,None),(1,0x879a,None,None),(1,0x8730,None,None),(1,0x87a0,None,None),(1,0x87bd,None,None)],syms=[]),
   dict(recs=[(0,0,0,None)],syms=[(VE,AT,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,0,None)],syms=[(MA,AT,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,0,None)],syms=[(SC,AT,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,0,None)],syms=[(VE,AT,0,0,1,3)],nslots=16),
   dict(recs=[(0,0,None,0)],syms=[(VE,UN,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,None,0)],syms=[(MA,UN,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,None,0)],syms=[(SC,UN,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,0,None)],syms=[(VE,UN,0,0,0,0)],nslots=16),
   dict(recs=[(0,0,0,0)],syms=[(VE,AT,0,0,0,0)],nslots=16,used=(0,1,2,3)),
   dict(recs=[(0,0,None,0)],syms=[(VE,UN,0,0,0,0)],nslots=16,used=tuple(range(16))),
   dict(recs=[(0,0,None,0)],syms=[(MA,UN,0,0,0,0)],nslots=16,used=tuple(range(16))),
   dict(recs=[(0,0,None,0)],syms=[(SC,UN,0,0,0,0)],nslots=16,used=tuple(range(16))),
   dict(recs=[(1,0x879d,None,None),(0,0,0,None)],syms=[(VE,AT,0,0,0,0)],nslots=16,ctxflags=0x1c00,shflags={0x71:0x01000000}),
   dict(recs=[(1,0x879a,None,None)],syms=[],ctxflags=0x1c00,shflags={0x6c:0x01000000})]
if __name__=='__main__': open('fr_extvs_preparehardwareprogram.spec','w').write(gen(V))
