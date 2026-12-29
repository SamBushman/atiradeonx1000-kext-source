#!/usr/bin/env python3
"""prove_dead_ppup.py (G, Dec 28): blocks 0x25cf8, 0x25f08, 0x25f1c of stock GLEngine _glePPUpdateProgram (0x25abc) are unreachable.
Each is the `b 0x25f90` fall-out of a compare ladder on a value produced by `rlwinm rX,rY,SH,30,31` (an unsigned 2-bit value 0..3) compared with SIGNED cmpwi; the ladder tests 0,1,2,3 exhaustively, so the fall-out needs an impossible value.
usage: prove_dead_ppup.py [IMG]"""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
import z3
IMG=sys.argv[1] if len(sys.argv)>1 else '/home/sam/g5logs/g181/emu/j137/GLEngine_stockcopy'
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
def dis(a,b):
    for p in range(a,b,4):
        for i in md.disasm(m[p:p+4],p): print('%x %s %s'%(p,i.mnemonic,i.op_str))
print('--- ladder 1 (op 4, 0x25cd4..0x25d08)'); dis(0x25cd4,0x25d08)
print('--- ladder 2 (0x25eec..0x25f34)'); dis(0x25eec,0x25f34)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
def preds(a,b):
    into=[]
    for p in range(lo,lo+sz,4):
        for i in md.disasm(m[p:p+4],p):
            mn=i.mnemonic
            if mn.startswith('b') and not mn.startswith(('blr','bctr','bclr','bnelr','beqlr','bltlr','bgtlr','blelr','bgelr')) and i.op_str:
                try: t=int(i.op_str.split(',')[-1].strip(),16)
                except ValueError: continue
                if a<=t<=b: into.append((hex(p),mn,hex(t)))
    return into
# jump tables of this function: (table base, entries): targets must not name any dead block
w=lambda a:struct.unpack('>I',m[a:a+4])[0]
tg=set()
for base,n in ((0x25bb4,17),(0x25c48,7),(0x25d80,6),(0x25e98,6)):
    tg|={(base+w(base+4*k))&0xffffffff for k in range(n)}
DEAD=(0x25cf8,0x25f08,0x25f1c)
print('jump-table targets that equal a dead block:',[hex(x) for x in sorted(tg) if x in DEAD] or 'none')
print('branches into [0x25cf8]:',preds(0x25cf8,0x25cf8)); print('branches into [0x25ef0,0x25f20] (ladder 2 interior):',preds(0x25ef0,0x25f20)); print('branches into [0x25cd8,0x25d08] (ladder 1 interior):',preds(0x25cd8,0x25d08))
dw=[hex(p) for s in I.sects if s[0]!='__text' for p in range(s[1],s[1]+s[2],4) if 0x25cd4<=struct.unpack('>I',m[p:p+4])[0]<=0x25f34]
print('data words pointing into the function interior (non-text sections):',dw)
x=z3.BitVec('x',32)
def rot(v,n): return z3.RotateLeft(v,n)
def sgt(a,b): return a>b
# ladder 1: r2 = rlwinm(r0,0x17,0x1e,0x1f) = rotl(x,23)&3 ; 0x25ce8 beq r2==1 ; 0x25cec bgt r2>1 (signed) ; 0x25cf4 beq r2==0 ; fall -> 0x25cf8
r2=rot(x,23)&3; s=z3.Solver(); s.add(r2!=1, z3.Not(r2>1), r2!=0)
print('z3 (all 2^32 x): entry condition of 0x25cf8 ->',s.check())
# ladder 2: r0 = rlwinm(r8,0x12,0x1e,0x1f) = rotl(x,18)&3 ; 0x25ef8 beq r0==1 ; 0x25efc bgt r0>1 ; 0x25f04 beq r0==0 ; fall -> 0x25f08
r0=rot(x,18)&3
s=z3.Solver(); s.add(r0!=1, z3.Not(r0>1), r0!=0); print('z3: entry condition of 0x25f08 ->',s.check())
# 0x25f0c: bgt taken (r0>1) ; 0x25f10 beq r0==2 no ; 0x25f18 beq r0==3 no ; fall -> 0x25f1c
s=z3.Solver(); s.add(r0>1, r0!=2, r0!=3); print('z3: entry condition of 0x25f1c ->',s.check())
