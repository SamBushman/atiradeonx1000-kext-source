#!/usr/bin/env python3
"""gen_das.py -> das_spec.spec: _gleDrawArraysSyncState(ctx, record) (G Dec 28)"""
import random
random.seed(9)
base=open('../gle_leaf7_dec28/base_types.spec').read()
body=open('../gle_leaf7_dec28/ctxA_body.txt').read()
hdr=base+"\ntype NVOBJ 0x100\n  randfill 0 0x100 0x40000000\n  u16 0xb4 0 9\n"
B=[0,1,3,4,7,8,0xb,0xc,0x10,0x11]
def w(): return (random.choice(B)<<24)|(random.choice(B)<<16)|(random.choice(B)<<8)|random.choice(B)
L=[]
for k in range(16):
    L.append('type DASREC%d 0x200\n  randfill 0 0x200 0x40000000\n  pick 0x4 1 2 3\n  pick 0x8 0 0x10 0x20 0x30'%k)
    L.append('  pick 0xc %s'%' '.join('%#x'%w() for _ in range(8)))
    L.append('  pick 0x10 %s'%' '.join('%#x'%w() for _ in range(8)))
    for off in (0x14,0x18):
        L.append('  pick %#x %s'%(off,' '.join('%#x'%w() for _ in range(8))))
    L.append('type DASCTX%d 0x18700\n%s\n  pick 0x4df8 0 0x01000000 0x02000000\n  fnq 0x4de0 1 0\n  pick 0x486c 0 1 2 3'%(k,body))
    L.append('func _gleDrawArraysSyncState\n  arg 0 ptr DASCTX%d\n  arg 1 ptr DASREC%d'%(k,k))
open('das_spec.spec','w').write(hdr+'\n'.join(L)+'\n')
