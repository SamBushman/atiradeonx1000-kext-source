import re
L=open('spec_glBitmap_g2.spec').read().split('\n')
# line numbers (1-based) from g2: first variant types 1-50 (A13_2,A13_3,A13_4,A13_0,A13_1 + func), regular N1..N6 blocks to 347, 5 duplicate func blocks 348-362
first=L[0:50]              # types + func 1
mid=L[50:347]              # func1 header already inside first? keep g2 up to line 347 (N6 func)
# g2 lines 1..347 are the 7 regular variants; drop the 5 duplicate func copies
import re as _r2
_parts=_r2.split(r'(?m)^(?=type |func )','\n'.join(L))
_last=max(i for i,p in enumerate(_parts) if p.startswith('func') and ('_N' in p))
base=''.join(_parts[:_last+1])
base=base.replace('0x75b0','0x8600')
import re as _r
base=_r.sub(r'(?m)^(  pick 0xec [^\n]*)\n',r'\1\n  pick 0xd4 0\n  pick 0xc4 0\n',base)
# base variants: allow equal/unequal bytes beyond the old ctx size (stock reads 0x85a6/0x85a8 of the ctx allocation)
base=re.sub(r"(type A13_0\w* 0x8600\n  randfill 0 0x8600 0x40000000\n)",r"\1  u8 0x85a6 0 1\n  u8 0x85a8 0 1\n",base)
# extract the A13_0 block of variant 1 (lines 9-45) as the targeted template
blk=[];on=False
for l in L:
    if l.startswith('type A13_0 '): on=True
    elif l.startswith('type A13_1 ') and on: break
    if on: blk.append(l)
tmpl='\n'.join(blk).replace('0x75b0','0x8600')
tmpl='\n'.join(blk).replace('0x75b0','0x8600')
def variant(tag,over,objptr=False,fn=None):
    t=tmpl.replace('A13_0','A13_0_%s'%tag)
    t=t.replace('  ptr 0x468c','  ptr 0x4684 A13_P_%s\n  ptr 0x4680 A13_Q_%s\n  ptr 0x468c'%(tag,tag))
    t=t.replace('  ptr 0x468c A13_2','  ptr 0x468c A13_2_%s'%tag).replace('  ptr 0x4854 A13_3','  ptr 0x4854 A13_3_%s'%tag).replace('  ptr 0x744c A13_4','  ptr 0x744c A13_4_%s'%tag)
    offs=set(o.split()[1] for o in over)
    t='\n'.join(l for l in t.split('\n') if not (len(l.split())>1 and l.split()[0] in('pick','u8','u16','fnq','set') and l.split()[1] in offs))
    t+='\n'+'\n'.join('  '+o for o in over)
    ty=['type A13_P_%s 0x400\n  randfill 0 0x400 0x40000000\n  pick 0x128 0 1 2'%tag,'type A13_Q_%s 0x400\n  randfill 0 0x400 0x40000000'%tag,'type A13_2_%s 0x90\n  randfill 0 0x90 0x40000000\n  u8 0x79 0 3'%tag,
        'type A13_3_%s 0x40\n  randfill 0 0x40 0x40000000'%tag,
        'type A13_4_%s 0x100\n  randfill 0 0x100 0x40000000\n  pick 0xec %s\n  pick 0xd4 0\n  pick 0xc4 0'%(tag,'1' if objptr else '0 0 0 0 0 0 0 1')]
    a1=['type A13_1_%s 0x40\n  randfill 0 0x40 0x40000000\n  pick 0x0 1 2 4 8 0x10\n  pick 0x4 1 2 4 8 0x10\n  pick 0x18 0 1 2 3 4 8 0x10 0x1701'%tag,
        'func _glBitmap_ListExec\n  arg 0 ptr A13_0_%s\n  arg 1 ptr A13_1_%s'%(tag,tag)]
    return '\n'.join(ty)+'\n'+t+'\n'+'\n'.join(a1)+'\n'
com=['u8 0x2ef 1 3','pick 0x5434 0','pick 0x50ac 0','pick 0x505c 0','pick 0x50b0 0','u8 0x4691 1 3','u8 0x85a6 0 0','u8 0x85a8 0 0','pick 0x314 1','pick 0x4a10 0xffff0000','pick 0x4e1c 0x1c00','u8 0x4664 0 0','pick 0x5430 0','u8 0x7580 0 0','u8 0x7581 0 0']
out=base
out+=variant('T1',com+['fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x7574 0'])
out+=variant('T2',com+['u8 0x7580 1 1','fnq 0x4788 0 0','u8 0x759d 0 0','pick 0x7574 0'])
out+=variant('T3',com+['u8 0x7580 1 1','fnq 0x4788 0 4','u8 0x759d 1 1','pick 0x7574 0'])
out+=variant('T4',com+['fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x7574 0'],objptr=True)
out+=variant('T5',com+['u8 0x7580 1 1','fnq 0x4788 0 8 0xc','u8 0x759d 0 0','pick 0x7574 0'])
out+=variant('T6',com+['u8 0x7580 1 1','u8 0x7581 0 0','fnq 0x4788 0 8 9 0xc 0xd','u8 0x759d 0 1','pick 0x7574 0'],objptr=True)
out+=variant('T7',com+['fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x7574 0','pick 0x31c 1','u8 0x2e54 1 1','u8 0x3094 1 1','pick 0x2e5c 0','pick 0x309c 0'])
out+=variant('T8',com+['fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x7574 0','pick 0x31c 1','u8 0x2e54 0 1','u8 0x3094 1 1','pick 0x2e5c 0','pick 0x309c 0'])
open('spec_glBitmap_g5.spec','w').write(out)
