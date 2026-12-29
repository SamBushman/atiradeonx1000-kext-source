#!/usr/bin/env python3
# H independent re-verification (Dec 28) of G's claim: block 0x134dd0 (li r2,1) of BitSet__clearAllWords in STOCK GLDriver (md5 5d63b5e3) is unreachable. Own code, capstone, no use of G's script.
# usage: H_verify_dead_block.py STOCK_GLDRIVER_FAT
import struct,sys
from capstone import *
f=open(sys.argv[1],'rb').read(); n=struct.unpack('>I',f[4:8])[0]; off=0
for i in range(n):
    ct,cs,o,sz,al=struct.unpack('>IIIII',f[8+20*i:28+20*i])
    if ct==18: off=o
s=f[off:]; ncmds=struct.unpack('>I',s[16:20])[0]; p=28; text=None
for _ in range(ncmds):
    cmd,cs=struct.unpack('>II',s[p:p+8])
    if cmd==1:
        ns=struct.unpack('>I',s[p+48:p+52])[0]; q=p+56
        for _ in range(ns):
            sn=s[q:q+16].rstrip(b'\0'); a,sz_,o=struct.unpack('>III',s[q+32:q+44])
            if sn==b'__text': text=(a,sz_,o)
            q+=68
    p+=cs
ta,ts,to=text; md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
for a in range(0x134db0,0x134de8,4):
    for i in md.disasm(s[to+(a-ta):to+(a-ta)+4],a): print(hex(a),i.mnemonic,i.op_str)
tg=set(range(0x134db4,0x134de8,4)); hits=[]
for a in range(ta,ta+ts,4):
    w=struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]; op=w>>26
    if op==18:
        li=w&0x03fffffc; li=li-(1<<26) if li&(1<<25) else li; t=li if (w>>1)&1 else a+li
    elif op==16:
        bd=w&0xfffc; bd=bd-(1<<16) if bd&0x8000 else bd; t=bd if (w>>1)&1 else a+bd
    else: continue
    if t in tg: hits.append((hex(a),hex(t)))
print('branches into interior (0x134db4..0x134de4):',hits)
dh=[(hex(o),hex(struct.unpack('>I',s[o:o+4])[0])) for o in range(0,len(s)-3,4) if 0x134db0<=struct.unpack('>I',s[o:o+4])[0]<0x134de8]
print('aligned words in the image slice pointing into the function:',dh)
print('guard: beqlr@0x134dbc returns for r0==0 => r0!=0 after; cmplwi cr7,r0,1 is unsigned: LT=(r0<1)=(r0==0)=false; bge@0x134dcc (branch if !LT) is always taken to 0x134dd8; 0x134dd0 only reached by bge fall-through => unreachable (0 predecessors besides it)')
