#!/usr/bin/env python3
"""gen_asm.py: R300VMachineAssembler__vslot14_assembleInstruction (stock 19d1f4, 572 bytes) graph spec generator (fork F, Dec 19). Object model decoded from the callees
(encodeDestinationWord, RegAlloc__registerOfInst, IRInst__getOperandRecord/Source, opcodeInfoIsVsFlagBit2, KhanVsOpcodeTraits[opcode*0x38] bit2 = opcodes 52..103,159,161,..).
this: +8 slot table, +0xc compiler (+0x30c hw limits obj {vtable: +0x16c -> opcode table, +0x138 query}, +0x6c4 register allocator {+0x458 table}), +0x44 words, +0x58 slot, +0x7c dual flag, +0x88 info.
inst: +0 vtable (+0x14 numSources, +0x24/+0x50/+0x60 queries), +0x88 -> info {+8 opcode}, operand record k at +0x8c+0x18k (+4 source vreg, +0xc kind, +0x10 swizzle), +0x94/+0x98 dest reg index/class, +0x11c mode (2/3)."""
import sys
def one(tag,nsrc=0,opc=0,mode=0,dual=0,cls=0):
    s='_'+tag
    o=['type AVINFO%s 0x40'%s,'  set 0x8 %d'%opc,
       'type AVVT%s 0x100'%s,'  fnq 0x14 0 %d'%nsrc,'  fnq 0x50 5 0','  fnq 0x24 6 0','  fnq 0x60 7 0',
       'type AVINST%s 0x300'%s,'  ptr 0x0 AVVT%s'%s,'  ptr 0x88 AVINFO%s'%s,'  set 0x98 %d'%cls,'  set 0x11c %d'%mode]
    for off in (0x90,0xa8,0xc0,0xd8): o.append('  ptr 0x%x AVVREG'%off)
    o+=['type AVTHIS%s 0x200'%s,'  ptr 0x8 AVSLOT','  ptr 0xc AVCOMP','  ptr 0x44 AVWORDS','  set 0x58 1','  set 0x7c %d'%dual,'  ptr 0x88 AVINFO%s'%s]
    f=['func R300VMachineAssembler__vslot14_assembleInstruction','  arg 0 ptr AVTHIS%s'%s,'  arg 1 ptr AVINST%s'%s]
    return o,f
def gen(variants):
    hdr=['type AVSLOT 0x100','type AVWORDS 0x100','type AVTBL 0x2000','type AVALLOC 0x800','  ptr 0x458 AVTBL','type AVHWVT 0x200','  fnqp 0x16c 1 AVTBL','  fnq 0x138 4 0',
         'type AVHW 0x20','  ptr 0x0 AVHWVT','type AVCOMP 0x800','  ptr 0x30c AVHW','  ptr 0x6c4 AVALLOC','type AVVRVT 0x100','  fnq 0x50 2 0','  fnq 0x60 3 0','type AVVREG 0x200','  ptr 0x0 AVVRVT']
    t=[];f=[]
    for k,v in enumerate(variants):
        a,b=one('v%d'%k,**v); t+=a; f+=b
    return '\n'.join(hdr+t+f)+'\n'
V=[dict(),dict(nsrc=1),dict(nsrc=2),dict(nsrc=3),dict(mode=2),dict(mode=3),dict(opc=52,dual=1),dict(opc=52,dual=0),dict(nsrc=2,opc=52,dual=1)]
if __name__=='__main__':
    open('fr_r300vma_assembleinstruction.spec','w').write(gen(V))
