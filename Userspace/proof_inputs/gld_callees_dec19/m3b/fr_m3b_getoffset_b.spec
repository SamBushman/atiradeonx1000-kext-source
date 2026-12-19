# _PPCRuntimeCompilerGetOffsetInRegister (stock 97bda07c) mech3 valid-graph spec getoffset_b (fork F, Dec 19, gen_m3b.py): selector 0: byte at +0x10 = 1: returns table[1] = 0x99
type M3TBL 0x40
  set 0x0 0x77
  set 0x4 0x99
type M3CMP 0x100
  set 0x3c 0x0
  ptr 0x40 M3TBL
  set 0x48 0x01000000
func _PPCRuntimeCompilerGetOffsetInRegister
  arg 0 ptr M3CMP
  arg 1 pick 1
