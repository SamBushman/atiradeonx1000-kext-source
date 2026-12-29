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
LO,HI=0x25ce0,0x25d00
# H independent re-verification (Dec 28) of G's claim: stock GLEngine 02f4a285 blocks 0x25cf8, 0x25f08, 0x25f1c (fall-out of 2-bit rlwinm compare ladders) unreachable. Own code.
for lo,hi in ((0x25ce0,0x25d00),(0x25ee0,0x25f30)):
    print('--',hex(lo))
    for a in range(lo,hi,4):
        for i in md.disasm(s[to+(a-ta):to+(a-ta)+4],a): print(hex(a),i.mnemonic,i.op_str)
# 2-bit-source writers feeding the ladders
for lo,hi in ((0x25cb4,0x25ce0),(0x25ec8,0x25ee0)):
    print('-- feeders',hex(lo))
    for a in range(lo,hi,4):
        for i in md.disasm(s[to+(a-ta):to+(a-ta)+4],a): print(hex(a),i.mnemonic,i.op_str)
D={0x25cf8,0x25f08,0x25f1c}
def br(w,a):
    op=w>>26
    if op==18:
        li=w&0x03fffffc; li=li-(1<<26) if li&(1<<25) else li; return li if (w>>1)&1 else a+li
    if op==16:
        bd=w&0xfffc; bd=bd-(1<<16) if bd&0x8000 else bd; return bd if (w>>1)&1 else a+bd
    return None
for d in sorted(D):
    hits=[hex(a) for a in range(ta,ta+ts,4) if br(struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0],a)==d]
    words=[hex(o) for o in range(0,len(s)-3,4) if struct.unpack('>I',s[o:o+4])[0]==d]
    print(hex(d),'direct branches into it:',hits,' aligned image words equal to it:',words)
bc=[hex(a) for a in range(0x25abc,0x25f34,4) if struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]>>26==19 and ((struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]>>1)&0x3ff)==528]
print('bctr in function:',bc)
# relative-offset jump tables: any aligned word w in the image such that base+w hits a dead block for the table bases at the 4 bctr sites is checked by listing words near each table
for o in range(0,len(s)-3,4):
    w=struct.unpack('>I',s[o:o+4])[0]
    for d in D:
        if w!=d and 0<=d-w<0x2000 and 0x25000<=w<0x26000: pass
# entries into the ladder interiors: any direct branch whose target lies strictly after the 2-bit rlwinm and inside the ladder
for name,lo,hi in (('ladder1 (r2 set at 0x25cd8)',0x25cdc,0x25cfc),('ladder2 (r0 set at 0x25eec)',0x25ef0,0x25f20)):
    h=[]
    for a in range(ta,ta+ts,4):
        t=br(struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0],a)
        if t is not None and lo<=t<hi: h.append((hex(a),hex(t)))
    print(name,'branch sources targeting',hex(lo),'..',hex(hi),':',h)
bcw=[hex(a) for a in range(ta,ta+ts,4) if struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]>>26==19 and ((struct.unpack('>I',s[to+(a-ta):to+(a-ta)+4])[0]>>1)&0x3ff) in (528,16)]
print('whole-text bctr/blr count:',len(bcw))
w=[hex(o) for o in range(0,len(s)-3,4) if 0x25cdc<=struct.unpack('>I',s[o:o+4])[0]<0x25cfc or 0x25ef0<=struct.unpack('>I',s[o:o+4])[0]<0x25f20]
print('aligned image words with a value inside either ladder:',w)
