#!/usr/bin/env python3
"""prove_dead_ra.py (G): block 0xc5b10 of psnRaReleaseUse (stock GLDriver 0xc59c0..0xc5c04) is unreachable. usage: prove_dead_ra.py [IMG]"""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
import z3
IMG=sys.argv[1] if len(sys.argv)>1 else '/home/sam/g5logs/g181/emu/gld/stock_gld'
F=0xc59c0; END=0xc5c04; DEAD=0xc5b10
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
for p in range(DEAD-0x20,DEAD+0x14,4):
    for i in md.disasm(m[p:p+4],p): print('%x %s %s'%(p,i.mnemonic,i.op_str))
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
into=[];ext=[]
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p):
        if i.mnemonic.startswith('b') and not i.mnemonic.startswith(('blr','bctr','bclr','bnelr','beqlr')) and i.op_str:
            try: t=int(i.op_str.split(',')[-1].strip(),16)
            except ValueError: continue
            if t==DEAD: into.append((hex(p),i.mnemonic))
            if F<t<END and not (F<=p<END): ext.append((hex(p),i.mnemonic,hex(t)))
print('branches targeting 0x%x exactly:'%DEAD,into)
mid=[]
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p):
        if i.mnemonic.startswith('b') and not i.mnemonic.startswith(('blr','bctr','bclr','bnelr','beqlr')) and i.op_str:
            try: t=int(i.op_str.split(',')[-1].strip(),16)
            except ValueError: continue
            if 0xc5af0<t<=DEAD: mid.append((hex(p),i.mnemonic,hex(t)))
print('branches targeting (0xc5af0, 0x%x] (any mid-region entry that could bypass the r0=r7-1 setup):'%DEAD,mid)
print('branches from OUTSIDE the function into its interior:',ext)
dw=[(s[0],hex(p),hex(struct.unpack('>I',m[p:p+4])[0])) for s in I.sects if s[0]!='__text' for p in range(s[1],s[1]+s[2],4) if F<struct.unpack('>I',m[p:p+4])[0]<END]
print('data words pointing into (F,END):',dw)
r10=z3.BitVec('r10',32); r7=z3.BitVec('r7',32); s=z3.Solver()
# 0xc5af0: cmplw r10,r7 ; bge 0xc5b3c  -> reaches 0xc5af8 only if r10 <u r7
# 0xc5af8: addi r0,r7,-1 ... 0xc5b08: cmplw r10,r0 ; ble 0xc5b24 -> falls to 0xc5b10 only if r10 >u r0
s.add(z3.ULT(r10,r7), z3.UGT(r10,r7-1))
print('z3 (all 2^32 x 2^32): entry condition of 0x%x = (r10 <u r7) and (r10 >u r7-1) ->'%DEAD, s.check())
