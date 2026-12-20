#!/usr/bin/env python3
"""Machine-assembler destination setters (R300 / R520), fork F Dec 20. this: record table (0x48 stride), ctx (+0x9374 max-register word), inst: dest idx +0x94, class +0x98, +0x12c compare/flag, +0x14 flags, operand 0 record at inst+0x8c (lanes word +0x10 -> inst+0x9c; byte +0x13 -> inst+0x9f)."""
hdr='''type MA_REC 0x1000
type MA_CTX 0x9400
  pick 0x9374 0 2 20
type MA_INST 0x200
  pick 0x94 0 1 3 7
  pick 0x98 9 8 0x2c 1 0 9
  pick 0x12c 0 1 2 3 4 5 7
  pick 0x14 0 0x1000
  pick 0x9c 0 0x01000000 0x00010000 0x00000100 0x00000001 0x01010101 0x01010100 0x00010100
type R300_THIS 0x100
  ptr 0x58 MA_REC
  ptr 0x5c MA_CTX
  pick 0x60 0 1
type R520_THIS 0x100
  ptr 0xa8 MA_REC
  ptr 0xac MA_CTX
  pick 0x60 0 1
'''
def f(name,this,n5):
    s='func %s\n  arg 0 ptr %s\n  arg 1 pick 0 1\n  arg 2 pick 0 1\n  arg 3 ptr MA_INST\n'%(name,this)
    if n5: s+='  arg 4 pick 0x00010002 0x1234abcd 0\n'
    return s
open('fr_r300_setTempDestination.spec','w').write(hdr+f('R300MachineAssembler__setTempDestination','R300_THIS',1))
open('fr_r300_setOutputDestination.spec','w').write(hdr+f('R300MachineAssembler__setOutputDestination','R300_THIS',0))
for n,five in (('R520MachineAssembler__vslot72_setTempDestination',1),('R520MachineAssembler__vslot73_setOutputDestination',0),('R520MachineAssembler__vslot74_setPredicateSetDestination',0)):
    open('fr_%s.spec'%n.split('__')[1],'w').write(hdr+f(n,'R520_THIS',five))
