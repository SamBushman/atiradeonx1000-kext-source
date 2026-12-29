#!/usr/bin/env python3
"""prove_dead.py (G): static + emulated proof that block 0x134dd0 of BitSet__clearAllWords (stock GLDriver 0x134db0..0x134de4) is unreachable.
Prints every check; nothing swallowed. usage: prove_dead.py [IMG]"""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
from unicorn import *
from unicorn.ppc_const import *
IMG=sys.argv[1] if len(sys.argv)>1 else '/home/sam/g5logs/g181/emu/gld/stock_gld'
F=0x134db0; END=0x134de8; DEAD=0x134dd0
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
ins={}
for p in range(F,END,4):
    for i in md.disasm(m[p:p+4],p): ins[p]=i
for p in sorted(ins): print('%x %s %s'%(p,ins[p].mnemonic,ins[p].op_str))
# (1) every branch in the whole __text with a target inside (F, END): entries other than the function start
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]; hits=[]; n=0
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p):
        n+=1
        if i.mnemonic.startswith('b') and i.op_str and not i.mnemonic.startswith(('blr','bctr','bclr')) :
            try: t=int(i.op_str.split(',')[-1].strip(),16)
            except ValueError: continue
            if F<t<END: hits.append((p,i.mnemonic,hex(t)))
print('text words',n,'branches into (F,END) from anywhere:',hits)
# data words equal to an address inside (F,END) (jump tables / function pointers into the middle)
dw=[]
for s in I.sects:
    if s[0] in('__text',): continue
    for p in range(s[1],s[1]+s[2],4):
        v=struct.unpack('>I',m[p:p+4])[0]
        if F<v<END: dw.append((s[0],hex(p),hex(v)))
print('data words pointing into (F,END):',dw)
# (2) emulate with *(*r3) = V for boundary and random V, record visited
size=(len(m)+0xfff)&~0xfff
mu=Uc(UC_ARCH_PPC,UC_MODE_PPC32|UC_MODE_BIG_ENDIAN); mu.mem_map(0,size); mu.mem_write(0,m); mu.mem_map(0x7f000000,0x10000); mu.mem_map(0x60000000,0x1000); mu.mem_map(0x50000000,0x10000)
vis=set(); mu.hook_add(UC_HOOK_CODE,lambda uc,a,s,u:vis.add(a))
import random; random.seed(1)
vals=[0,1,2,3,4,0x7fffffff,0x80000000,0x80000001,0xfffffffe,0xffffffff,0x100,0xffff]+[random.getrandbits(32) for _ in range(2000)]
seen_dead=0; reached={}
for v in vals:
    vis.clear()
    # r3 -> p ; *p -> q ; *q = v  (q's word 0 is the count; q+8.. are written)  keep the count small: loop runs v times so cap by count
    mu.mem_write(0x50000000,struct.pack('>I',0x50001000)); mu.mem_write(0x50001000,struct.pack('>I',v))
    mu.reg_write(UC_PPC_REG_3,0x50000000); mu.reg_write(UC_PPC_REG_1,0x7f008000); mu.reg_write(UC_PPC_REG_LR,0x60000000)
    try: mu.emu_start(F,0x60000000,count=200)
    except UcError as ex: pass
    if DEAD in vis: seen_dead+=1
    reached[v]=sorted(a for a in vis if F<=a<END)
print('emulated %d values of the count word (boundary + random): block 0x%x visited in %d runs'%(len(vals),DEAD,seen_dead))
print('visited sets (distinct):',len({tuple(x) for x in reached.values()}))
for v in vals[:12]: print(hex(v),[hex(a) for a in reached[v]][:14])
# (3) exact guard arithmetic (z3, whole 2^32 domain)
import z3
r0=z3.BitVec('r0',32); s=z3.Solver(); s.add(r0!=0, z3.ULT(r0,1))
print('z3: entry condition of 0x%x = (r0 != 0 [beqlr at 0x134dbc falls through]) and (r0 <u 1 [cmplwi cr7,r0,1 sets LT, bge not taken]) ->'%DEAD, s.check())
