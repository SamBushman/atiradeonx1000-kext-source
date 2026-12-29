import re
s=open('spec_reg.spec').read()
a=s.index('func extvsOperandDataType'); b=s.index('type A14_0')
H=lambda v:' '.join('%#x'%x for x in v)
L=['type EV_TBL 0x200','  randfill 0 0x200 0x40000000']
for k in range(3):
    o=0x54*k
    L+=['  pick %#x %s'%(o+0x28,H([0x87c0,0x87c1,0x87c2,0x87c4,0xffffffff,0x87c5])),'  pick %#x %s'%(o+0x24,H([0x87bf,0x87c0,0x87be,0x87c1])),'  u8 %#x 0 1'%(o+0x44),'  pick %#x %s'%(o+0x48,H([0xf,0]))]
L+=['type EV_CTX 0x40','  randfill 0 0x40 0x40000000','  ptr 0x4 EV_TBL']
L+=['type EV_OP1 0x40','  randfill 0 0x40 0x40000000','  pick 0x0 1','  pick 0x4 '+H([0x610e,0x610f,0x6110,0x6111,0x879a,0x87a0,0x87a4])]
L+=['type EV_OP1b 0x40','  randfill 0 0x40 0x40000000','  pick 0x0 1','  pick 0x4 '+H([0x87a5,0x87bd,0x8000,0x87a4])]
L+=['type EV_OP2 0x40','  randfill 0 0x40 0x40000000','  pick 0x0 2','  pick 0x4 0 1 2']
L+=['type EV_OP3 0x40','  randfill 0 0x40 0x40000000','  pick 0x0 0 3']
for t in ('EV_OP1','EV_OP1b','EV_OP2','EV_OP2','EV_OP3'):
    L+=['func extvsOperandDataType','  arg 0 ptr EV_CTX','  arg 1 ptr '+t]
s=s[:a]+'\n'.join(L)+'\n'+s[b:]
# types must precede funcs: they're inline before func (type lines precede first func use) -> fine
open('spec_ext.spec','w').write(s)
