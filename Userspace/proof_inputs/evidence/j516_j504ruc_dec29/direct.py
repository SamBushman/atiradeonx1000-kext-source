#!/usr/bin/env python3
"""direct.py (fork H Dec 29): every direct reference to a function entry in an image. usage: direct.py IMG NAME:ENTRYHEX ...
Finds (1) relative b/bl (opcode 18, AA=0) in __text whose target == entry, (2) aligned 32-bit words anywhere in the file image == entry, (3) lis/addi|ori pairs forming the absolute value (same rD chain, within 8 instructions)."""
import sys,struct
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
IMG=sys.argv[1]; I=e.Img(IMG,0); m=bytes(I.mem)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
W={p:struct.unpack('>I',m[p:p+4])[0] for p in range(lo,lo+sz,4)}
for a in sys.argv[2:]:
    nm,en=a.split(':'); en=int(en,16)
    bl=[];b=[]
    for p,w in W.items():
        if w>>26==18 and not (w>>1)&1:
            li=w&0x3fffffc; li=li-(1<<26) if li&0x2000000 else li
            if (p+li)&0xffffffff==en: (bl if w&1 else b).append(p)
    words=[p for p in range(0,len(m)-3,4) if struct.unpack('>I',m[p:p+4])[0]==en]
    pairs=[]
    for p,w in W.items():
        if w>>26==15:   # addis rD,rA(0),hi
            rd=(w>>21)&31; hi=w&0xffff
            for k in range(1,9):
                v=W.get(p+4*k)
                if v is None: break
                if (v>>26) in (14,24) and ((v>>16)&31)==rd:   # addi / ori
                    lo16=v&0xffff
                    val=((hi<<16)+ (lo16 if lo16<0x8000 else lo16-0x10000))&0xffffffff if v>>26==14 else (hi<<16)|lo16
                    if val==en: pairs.append(p)
    print('%s %x: bl %s b %s aligned-words %s lis/addi-pairs %s' % (nm,en,[hex(x) for x in bl],[hex(x) for x in b],[hex(x) for x in words],[hex(x) for x in pairs]))
