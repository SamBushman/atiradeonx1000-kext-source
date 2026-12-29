import re
L=open('spec_glDrawArraysOrElements_g2.spec').read().split('\n')
# line numbers (1-based) from g2: first variant types 1-50 (A16_2,A16_3,A16_4,A16_0,A16_1 + func), regular N1..N6 blocks to 347, 5 duplicate func blocks 348-362
first=L[0:50]              # types + func 1
mid=L[50:347]              # func1 header already inside first? keep g2 up to line 347 (N6 func)
# g2 lines 1..347 are the 7 regular variants; drop the 5 duplicate func copies
import re as _r2
_parts=_r2.split(r'(?m)^(?=type |func )','\n'.join(L))
_last=max(i for i,p in enumerate(_parts) if p.startswith('func') and ('_N' in p))
_fi=[i for i,p in enumerate(_parts) if p.startswith('func')]
base=''.join(_parts[:_fi[3]+1])   # g4: first 4 base variants only (16-func limit)
base=base.replace('0x75b0','0x8600')
import re as _r
base=_r.sub(r'(?m)^(  pick 0xec [^\n]*)\n',r'\1\n  pick 0xd4 0\n  pick 0xc4 0\n',base)
# base variants: allow equal/unequal bytes beyond the old ctx size (stock reads 0x85a6/0x85a8 of the ctx allocation)
base=re.sub(r"(type A16_0\w* 0x8600\n  randfill 0 0x8600 0x40000000\n)",r"\1  u8 0x85a6 0 1\n  u8 0x85a8 0 1\n",base)
# extract the A16_0 block of variant 1 (lines 9-45) as the targeted template
blk=[];on=False
for l in L:
    if l.startswith('type A16_0 '): on=True
    elif l.startswith('type A16_1 ') and on: break
    if on: blk.append(l)
tmpl='\n'.join(blk).replace('0x75b0','0x8600')
tmpl='\n'.join(blk).replace('0x75b0','0x8600')
def variant(tag,over,objptr=False,fn=None,rec=None,obj2=None,notbl=False):
    t=tmpl.replace('A16_0','A16_0_%s'%tag)
    t=t.replace('  ptr 0x468c','  ptr 0x4684 A16_P_%s\n  ptr 0x4680 A16_Q_%s\n  ptr 0x468c'%(tag,tag))
    t=t.replace('  ptr 0x468c A16_2','  ptr 0x468c A16_2_%s'%tag).replace('  ptr 0x4854 A16_3','  ptr 0x4854 A16_3_%s'%tag).replace('  ptr 0x744c A16_4','  ptr 0x744c A16_4_%s'%tag)
    if notbl: t='\n'.join(l for l in t.split('\n') if not l.startswith(('  ptr 0x4684','  ptr 0x4680')))
    offs=set(o.split()[1] for o in over)
    t='\n'.join(l for l in t.split('\n') if not (len(l.split())>1 and l.split()[0] in('pick','u8','u16','fnq','set') and l.split()[1] in offs))
    t+='\n'+'\n'.join('  '+o for o in over)
    o2=''.join('\n  '+o for o in (obj2 or []))
    ty=['type A16_P_%s 0x400\n  randfill 0 0x400 0x40000000\n  pick 0x128 0 1 2'%tag,'type A16_Q_%s 0x400\n  randfill 0 0x400 0x40000000'%tag,
        'type A16_2_%s 0x90\n  randfill 0 0x90 0x40000000\n  u8 0x79 0 3%s'%(tag,o2),
        'type A16_3_%s 0x4e0\n  randfill 0 0x4e0 0x40000000'%tag,
        ('type A16_4_%s 0x100\n  randfill 0 0x100 1\n  pick 0xec 1'%tag) if objptr is True else ('type A16_4_%s 0x100\n  randfill 0 0x100 0x40000000\n  pick 0xec %s\n  pick 0xd4 0\n  pick 0xc4 0'%(tag,'0' if objptr=='zero' else '0 0 0 0 0 0 0 1'))]
    r1=''.join('  '+r+'\n' for r in (rec or []))
    a1=['type A16_1_%s 0x50\n  randfill 0 0x50 0x40000000\n%s'%(tag,r1),
        'func _glDrawArraysOrElements_ListExec\n  arg 0 ptr A16_0_%s\n  arg 1 ptr A16_1_%s'%(tag,tag)]
    return '\n'.join(ty)+'\n'+t+'\n'+'\n'.join(a1)+'\n'
com=['set 0x31a8 0x3f800000','set 0x31ac 0x3f800000','fnq 0x46a8 1 0 1','u8 0x2ef 1 3','pick 0x5434 0','pick 0x50ac 0','pick 0x505c 0','pick 0x50b0 0','u8 0x4691 1 3','u8 0x85a6 0 0','u8 0x85a8 0 0','pick 0x314 1','pick 0x4a10 0xffff0000','pick 0x4e1c 0x1c00','u8 0x4664 0 0','pick 0x5430 0','u8 0x7580 0 0','u8 0x7581 0 0']
out=base
REC=['pick 0x0 1 2 3 4 5 6 7','pick 0x4 0 1 2 3','pick 0x14 1 2 3 4','pick 0x18 1 2 4 8','pick 0x1c 1 2 4','u8 0x20 1 1','u8 0x22 0 1','u8 0x30 1 1']
G=['u8 0x759c 1 1','pick 0x7574 0','fnq 0x46a4 1 0 1']
O2=['u8 0x79 0 0','u8 0x7b 0 0']
# T1: 0x7580==0 path (second tail a6acc), match branch -> a6d40 section, rec[0] bit 2 clear
out+=variant('T1',com+G+['u8 0x7580 0 0','u8 0x7581 0 0','fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x514c 0xff','pick 0x31c 1 0x1000000 1','u8 0x2e54 0 0','u8 0x3094 0 0'],rec=REC+['pick 0x0 1 3 5 7'],obj2=O2)
# T2: 0x7580==0, mismatch -> c8ba0 section; rec[0]&4 set
out+=variant('T2',com+G+['u8 0x7580 0 0','u8 0x7581 1 1','fnq 0x4788 0 0','u8 0x759d 0 0','pick 0x514c 0xff','pick 0x31c 1 0x10000 1','u8 0x2e54 0 0','u8 0x3094 0 0'],rec=REC+['pick 0x0 4 5 6 7'],obj2=O2)
# T3: 0x7580==0, r3&4 != 0 (a6a0c) and ctx 0x514c bits with rec bytes 0x10 / 0xc (a6d20, a6d30)
out+=variant('T3',com+G+['u8 0x7580 0 0','u8 0x7581 0 0','fnq 0x4788 0 4','u8 0x759d 1 1','pick 0x514c 0xff'],rec=REC+['pick 0x28 0x10100c0c 0x100c0c10 0x0c10100c','pick 0x2c 0x10100c0c 0x0c0c1010'],obj2=O2)
# T4: object 0xec=1 (a688c/a6898/a68a4 and a6b28)
out+=variant('T4',com+G+['u8 0x7580 0 0','u8 0x7581 0 0','fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x514c 0'],objptr=True,rec=REC,obj2=O2)
# T5: rec[0x18] negative -> a6758/a6764, then ok variants with 0x7580 != 0 (first tail, a67f4 after bl 0x44830: rec[0]&3==2)
out+=variant('T5',com+G+['u8 0x7580 1 1','u8 0x7581 0 0','fnq 0x4788 0 0 0x10','u8 0x759d 1 1'],rec=REC+['pick 0x18 0xffffffff 1 2 4 8 0xffffffff 1 2','pick 0x0 2 2 3 6'],obj2=O2)
# T6: 0x4664 != 0 loop path (a67bc / a68c8..a68e0) with ctx 0x324.. nonzero
out+=variant('T6',com+G+['u8 0x7580 0 0','u8 0x7581 0 0','u8 0x4664 1 1','fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x324 1 2','pick 0x514c 0'],rec=REC,obj2=O2)
# T7: object byte +0x79 != 0
out+=variant('T7',com+G+['u8 0x7580 0 0','u8 0x7581 0 0','fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x514c 0'],rec=REC,obj2=['u8 0x79 1 1','u8 0x7b 0 0'])
out+='type A16_V1 0x400\n  randfill 0 0x400 1\ntype A16_V2 0x400\n  randfill 0 0x400 1\n'
RF=lambda r0:['pick 0x0 %s'%r0,'ptr 0x4 A16_V1','pick 0x14 1 2 3','pick 0x18 1 2 4','pick 0x1c 1 2 4','u8 0x20 1 1','u8 0x22 0 1','u8 0x30 1 1']
F=G+['u8 0x7580 1 1','u8 0x7581 0 0','fnq 0x4788 0 0 0x10','u8 0x759d 1 1','pick 0x514c 0','u8 0x2e54 0 0','u8 0x3094 0 0','pick 0x31c 0','u8 0x85a4 0 0','ptr 0x4a60 A16_V2','pick 0x2e5c 0','pick 0x309c 0']
out+=variant('F1',com+F,rec=RF('1'),obj2=O2,notbl=True,objptr='zero')
out+=variant('F2',com+[x for x in F if not x.startswith('pick 0x31c')]+['pick 0x31c 1'],rec=RF('1'),obj2=O2,objptr='zero')
out+=variant('F3',com+[x for x in F if not x.startswith(('pick 0x31c','u8 0x2e54','u8 0x3094'))]+['pick 0x31c 1','u8 0x2e54 1 1','u8 0x3094 1 1'],rec=RF('1'),obj2=O2,objptr=True)
out+=variant('F4',com+[x for x in F if not x.startswith('pick 0x31c')]+['pick 0x31c 1','pick 0x50ac 1'],rec=RF('2'),obj2=O2,objptr='zero')
out+=variant('F5',com+[x for x in F if not x.startswith(('fnq 0x4788','u8 0x759d'))]+['fnq 0x4788 0 8 0xc','u8 0x759d 0 0'],rec=RF('1'),obj2=O2,objptr='zero')
open('spec_glDrawArraysOrElements_g5.spec','w').write(out)
