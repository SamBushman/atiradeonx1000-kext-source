import sys
s=open('base.spec').read().split('\n')
a=[i for i,l in enumerate(s) if l.startswith('type A11_4')][0]; b=[i for i,l in enumerate(s) if l.startswith('type A12_3')][0]
P=lambda off,vals:'  pick %#x %s'%(off,' '.join('%#x'%v for v in vals))
L=['type A11_4 0x400','  randfill 0 0x400 0x40000000','type A11_2 0x400','  randfill 0 0x400 0x40000000']
for k in range(7):
    L.append(P(0x18+8*k,[0x01000000,0x01000000,0x02000000]))
for k in range(7):
    if 0x1e+8*k!=0x2e: L.append('  u16 %#x 0 3'%(0x1e+8*k))
L.append(P(0x2c,[0x20])); L.append('  u16 0x2e 0x20 0x20')
L.append(P(0x54,[0,1,2]))
for k in range(4): L.append(P(0x100+8*k,[0x0c010000,0x0c010001,0x0c010002,0x0c010003,0]))
L+=['type A11_3 0x400','  randfill 0 0x400 0x40000000',P(0x20,[0,0x08000000,0x28000000,0x78000000,0x80000000,0xf8000000]),
'type A11_0 0x50','  randfill 0 0x50 0x40000000','  ptr 0x0 A11_2','  ptr 0xc A11_4',P(0x24,[0,2,4]),'  ptr 0x34 A11_3',
'type A11_1 0x40','  randfill 0 0x40 0x40000000',P(0,[0,1,2,3]),
'func fpilMapConstantRegister','  arg 0 ptr A11_0','  arg 1 pick 0 1 2 3 4','  arg 2 ptr A11_1']
open('spec_fpil.spec','w').write('\n'.join(s[:a]+L+s[b:]))
