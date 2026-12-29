#!/usr/bin/env python3
"""gen_r2.py -> r2_spec.spec: graph specs for _glePPUpdateProgram (arg1 ctx with program record at +0x4bc) and _gleSetupOutOfLineDrawPointers (G, Dec 28)"""
import random
random.seed(5)
base=open('../gle_leaf7_dec28/base_types.spec').read()
body=open('../gle_leaf7_dec28/ctxA_body.txt').read()
hdr=base+"\ntype NVOBJ 0x100\n  randfill 0 0x100 0x40000000\n  u16 0xb4 0 9\n"
ops=[0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17]
lows=[(x<<14)|(y<<8)|z for x in range(4) for y in range(8) for z in (0,1,2,3,0x1f,0x20,0x7f,0xff)]
L=[]
NK=16
# slot plan: 64 entry slots (16 alternatives x 4 entry slots); ops with a sub-switch (3,4,5,16) get 8 slots each, the other ops share the rest
others=[o for o in ops if o not in (3,4,5,16)]
plan=[3]*8+[4]*8+[5]*8+[16]*8
plan+= [others[i%len(others)] for i in range(64-len(plan))]
random.shuffle(plan)
def slotvals(op,idx):
    v=[]
    for j in range(8):
        if op==3: low=(j<<8)|random.choice([0,1,5,0x10,0xff])
        elif op==4: low=(j<<8)|random.choice([0,1,2,0x10,0x7f])
        elif op==5: low=(random.randrange(8)<<8)&0|(j<<1)|random.choice([0,1])|(random.choice([0,1,2,3])<<14)
        elif op==16: low=(((j+idx)%4)<<14)|(j<<8)|random.choice([0,1,0x20,0xff])
        else: low=random.choice(lows)
        v.append((op<<16)|low)
    return v
for k in range(NK):
    L.append('type PPREC%d 0x400\n  randfill 0 0x400 0x40000000\n  pick 0x28 2 3 4 4\n  pick 0x2c 8'%k)
    for e in range(4):
        L.append('  pick %#x %s'%(0x40+8*e,' '.join('%#x'%x for x in slotvals(plan[k*4+e],k*4+e))))
    L.append('  pick 0x44 0 1 2 3 4 5 6 7')
    L.append('type PPCTX%d 0x18700\n%s\n  pick 0x4b8 0x82000000 0x82000001 0 1 0x82010000 0x12345678 0x8200ffff 0x00010000\n  ptr 0x4bc PPREC%d'%(k,body,k))
    L.append('func _glePPUpdateProgram\n  arg 0 pick 0 1 2 3 4 0x1700 0x1701\n  arg 1 ptr PPCTX%d'%k)
L.append('type SOREC 0x100\n  randfill 0 0x100 0x40000000\n  u32 0x8 0 0x40\n  pick 0xc 0 0x01010101 0x04040404 0x05050505 0x00010400 0x04000004 0x08080808 0xffffffff\n  pick 0x10 0 0x01010101 0x04040404 0x00010400 0xffffffff\n  pick 0x14 0 0x01010101')
L.append('type SOCTX 0x18700\n%s\n  ptr 0x4a60 DR_OBJ\n  pick 0x85a4 0 0x01000000 0x02000000 0x03000000'%body)
L.append('func _gleSetupOutOfLineDrawPointers\n  arg 0 ptr SOCTX\n  arg 1 ptr SOREC')
open('r2_spec.spec','w').write(hdr+'\n'.join(L)+'\n')
