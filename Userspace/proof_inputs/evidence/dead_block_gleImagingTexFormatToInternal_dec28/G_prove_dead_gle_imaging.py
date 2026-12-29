#!/usr/bin/env python3
"""prove_dead_gle_imaging.py (G): block 0xd2604 of _gleImagingTexFormatToInternal (stock GLEngine 0xd24f4, size 560) is unreachable. usage: prove_dead_gle_imaging.py [IMG]"""
import sys
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
import z3
IMG=sys.argv[1] if len(sys.argv)>1 else '/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy'
F=0xd24f4; END=F+560; DEAD=0xd2604; MID=0xd25e4
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
for p in range(0xd25b8,0xd2610,4):
    for i in md.disasm(m[p:p+4],p): print('%x %s %s'%(p,i.mnemonic,i.op_str))
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]; into=[]
for p in range(lo,lo+sz,4):
    for i in md.disasm(m[p:p+4],p):
        if i.mnemonic.startswith('b') and not i.mnemonic.startswith(('blr','bctr','bclr','bnelr','beqlr','bltlr','bgtlr','blelr','bgelr')) and i.op_str:
            try: t=int(i.op_str.split(',')[-1].strip(),16)
            except ValueError: continue
            if MID<=t<=DEAD: into.append((hex(p),i.mnemonic,hex(t)))
print('branches targeting [0xd25e4,0xd2604]:',into)
import struct
dw=[(s[0],hex(p)) for s in I.sects if s[0]!='__text' for p in range(s[1],s[1]+s[2],4) if MID<=struct.unpack('>I',m[p:p+4])[0]<=DEAD]
print('data words pointing into the region:',dw)
r3=z3.BitVec('r3',32); s=z3.Solver()
s.add(z3.UGT(r3,0x84ea))            # 0xd25d4 cmplwi r3,0x84ea ; bgt 0xd25e4 (only way into 0xd25e4)
s.add(z3.ULE(r3,0x84ed), r3!=0x84ed)  # 0xd25bc bgt not taken ; 0xd25b4 beq 0x84ed not taken
s.add(r3!=0x84eb, r3!=0x84ec)       # 0xd25f0 beq 0x84eb ; 0xd2600 beq 0x84ec both not taken on the way to 0xd2604
print('z3 (all 2^32 r3): entry condition of 0x%x ->'%DEAD, s.check())
