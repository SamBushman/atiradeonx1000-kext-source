#!/usr/bin/env python3
"""sites_scan.py (fork H, Dec 28): own complete reference scan for given function start addresses: every direct branch (b/bl/bc/ba) to the start, every aligned data/text word equal to the start (also start+-0 only), count of bctr/bctrl/blrl. usage: sites_scan.py IMG name=addr ..."""
import sys,struct,re
sys.path.insert(0,'/home/sam/g5logs/g181/emu')
import emurun as e
from capstone import *
IMG=sys.argv[1]; F={a.split('=')[0]:int(a.split('=')[1],16) for a in sys.argv[2:]}
I=e.Img(IMG,0); m=bytes(I.mem); md=Cs(CS_ARCH_PPC,CS_MODE_32|CS_MODE_BIG_ENDIAN)
T=[s for s in I.sects if s[0]=='__text'][0]; lo,sz=T[1],T[2]
inv={v:k for k,v in F.items()}; ind=0; direct={k:[] for k in F}; ndec=0
for p in range(lo,lo+sz,4):
    w=struct.unpack('>I',m[p:p+4])[0]; op=w>>26
    if op==18:
        li=w&0x03fffffc; li=li-(1<<26) if li&(1<<25) else li; aa=(w>>1)&1; lk=w&1; t=li if aa else p+li
    elif op==16:
        bd=w&0xfffc; bd=bd-(1<<16) if bd&0x8000 else bd; aa=(w>>1)&1; lk=w&1; t=bd if aa else p+bd
    else:
        if op==19 and ((w>>1)&0x3ff)==528: ind+=1
        continue
    if t in inv: direct[inv[t]].append((hex(p),'bl' if lk else 'b/bc'))
for k in F: print(k,hex(F[k]),'direct refs:',direct[k])
words={k:[] for k in F}
for s in I.sects:
    for a in range(s[1],s[1]+s[2]-3,4):
        w=struct.unpack('>I',m[a:a+4])[0]
        if w in inv: words[inv[w]].append((s[0],hex(a)))
for k in F: print(k,'aligned words equal to the start:',words[k])
print('bctr/bctrl (op19 xo528) in text:',ind)
