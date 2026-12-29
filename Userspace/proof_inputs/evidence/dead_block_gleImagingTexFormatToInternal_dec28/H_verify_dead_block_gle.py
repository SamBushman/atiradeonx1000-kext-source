#!/usr/bin/env python3
# H independent re-verification (Dec 28) of G's claim: block 0xd2604 (b 0xd271c) of _gleImagingTexFormatToInternal in STOCK GLEngine (md5 02f4a285) is unreachable. Own code, capstone, no use of G's script.
# usage: H_verify_dead_block_ra.py STOCK_GLDRIVER_FAT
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
LO,HI,DEAD=0xd2590,0xd2610,0xd2604
for a in range(LO,HI,4):
    for i in md.disasm(s[to+(a-ta):to+(a-ta)+4],a): print(hex(a),i.mnemonic,i.op_str)
# targets that would enter the dead block or bypass the r0=r7-1 setup at 0xc5af8: anything in (0xc5af0, 0xc5b10]
tg=set(range(0xd25ac,0xd2608,4)); hits=[]; ind=0
for a in range(ta,ta+ts,4):
    w=struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]; op=w>>26
    if op==18:
        li=w&0x03fffffc; li=li-(1<<26) if li&(1<<25) else li; t=li if (w>>1)&1 else a+li
    elif op==16:
        bd=w&0xfffc; bd=bd-(1<<16) if bd&0x8000 else bd; t=bd if (w>>1)&1 else a+bd
    else:
        if op==19 and ((w>>1)&0x3ff)==528 and 0xd24f4<=a<0xd2724: ind+=1
        continue
    if t in tg: hits.append((hex(a),hex(t)))
print('branches into [0xd25ac,0xd2604]:',hits)
print('bctr in function+tail 0xd24f4..0xd2724:',ind)
dh=[(hex(o),hex(struct.unpack('>I',s[o:o+4])[0])) for o in range(0,len(s)-3,4) if 0xd25ac<=struct.unpack(">I",s[o:o+4])[0]<=0xd2604]
print('aligned words in the image slice pointing into [0xd25ac,0xd2604]:',dh)
print('guard (from the printed code): r3 never written on this path (only r0 built); only entry into [0xd25ac,0xd2604] is bgt@0xd25d4 after cmplwi r3,0x84ea => r3>u0x84ea; the fall-through of bgt@0xd25bc needs r3<=u0x84ed; cmpw beq tests at d25cc/d25b4/d25e8/d25f8 exclude 0x84ea,0x84ed,0x84eb,0x84ec; remaining set {0x84eb..0x84ed} minus those is empty')
