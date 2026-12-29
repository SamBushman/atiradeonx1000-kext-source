s=open('auto_gld_gap2_b1.spec').read()
H=lambda v:' '.join('%#x'%x for x in v)
# ConstKey__compareOrdered
a=s.index('type A34_0'); b=s.index('func ConstKey__compareOrdered')
L=[]
for n in ('A34_0','A34_1'):
    L+=['type %s 0x400'%n,'  randfill 0 0x400 0x40000000']
    for i in range(4):
        L.append('  pick %#x %s'%(0x1c+0x18*i,H([0,1,2,2])))
        L.append('  pick %#x %s'%(0x20+0x18*i,H([0,1,2,0x3f800000,0x40000000,0x7fc00000])))
    L.append('  pick 0x15c 0xf000000 0xf000000 0xf000000 0x3000000 0x1000000 0x8000000 0xc000000 0')
s=s[:a]+'\n'.join(L)+'\n'+s[b:]
# ConstantSlots__rowsCompatible
a=s.index('type A42_0'); b=s.index('func ConstantSlots__rowsCompatible')
L=[]
for n in ('A42_0','A42_1'):
    L+=['type %s 0x40'%n,'  randfill 0 0x40 0x40000000']
    for o in (0,4,8): L.append('  pick %#x 0 1 2'%o)
a2=s.index('func ConstantSlots__rowsCompatible'); b2=s.index('type A43_0')
new=s[:a]+'\n'.join(L)+'\nfunc ConstantSlots__rowsCompatible\n  arg 0 pick 0\n  arg 1 ptr A42_0\n  arg 2 ptr A42_1\n  arg 3 pick 0 1\n'+s[b2:]
open('spec_b2.spec','w').write(new)
