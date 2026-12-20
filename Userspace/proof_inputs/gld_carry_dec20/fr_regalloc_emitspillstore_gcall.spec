# GCALL VARIANT: first runs Compiler__initStaticLocals (builds the opcode-info vtables the IRInst ctor needs) as a gcall prelude, so the stock leg no longer faults without SC_PRE/RUNINIT (j90: stock-normal 0/150). Fork F Dec 20.
# v2 (H j112 fault: callee does lwz r2,0x88(obj); lwz r0,8(r2) with obj+0x88 NULL): NEWSRC, ADDRSRC, REF, REF2 now also carry +0x88 -> OPINFO like SPILL_INST/CHAIN_SRC. Fork F Dec 20.
# RegAlloc__emitSpillStore (stock 1312f4, head 145608): (inst, newSource, addressSource, ref, compiler). Fork F Dec 20.
# inst: flags +0x14 (0x200 = chain through source), +0x84 operand index of the chain source (0 -> operand 0's source +0x90), operand-0 record at +0x8c (lanes word +0x9c: bytes ==1 are cleared when the chain source writes that lane).
type ARENA 0x4000
  self 0x8 0x100
  self 0x10 0x3f00
type OPTS 0x800
type OPCT 0x400
  pick 0x0 0 4
  pick 0x38 0 4
  pick 0x70 0 4
  pick 0xa8 0 4
  pick 0xe0 0 4
type TVT 0x400
  fnqp 0x16c 3 OPCT
type TARGET 0x40
  ptr 0x0 TVT
type OPINFO 0x40
  pick 0x8 0 1 2 3
type COMPILER 0x800
  ptr 0x30c TARGET
  ptr 0x374 ARENA
  ptr 0x378 ARENA
  ptr 0x6c4 OPTS
type CHAIN_SRC 0x200
  ptr 0x88 OPINFO
  pick 0x14 0 0x200
  pick 0x84 0
  pick 0x9c 0 0x01000000 0x00010000 0x00000100 0x00000001 0x01010101
type SPILL_INST 0x200
  ptr 0x88 OPINFO
  pick 0x14 0 0x200 0x200
  set 0x84 0
  ptr 0x90 CHAIN_SRC 70
  pick 0x9c 0 0x01000000 0x00010000 0x00000100 0x00000001 0x01010101 0x01010100 0x00000101
type NEWSRC 0x200
  ptr 0x88 OPINFO
  set 0x94 0x3039
type ADDRSRC 0x200
  ptr 0x88 OPINFO
type REF 0x200
  ptr 0x88 OPINFO
  set 0x158 0x77
  ptr 0x8 REF2 50
type REF2 0x100
  ptr 0x88 OPINFO
func RegAlloc__emitSpillStore
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SPILL_INST
  arg 1 ptr NEWSRC
  arg 2 ptr ADDRSRC
  arg 3 ptr REF
  arg 4 ptr COMPILER
