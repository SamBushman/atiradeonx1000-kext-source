# _PPCRuntimeCompilerGetOffsetInRegister (stock 97bda07c) mech3 valid-graph spec getoffset_a (fork F, Dec 19, gen_m3b.py): register record 1 (+0x38): selector word +4 = 2, descriptor ptr +8 -> table, byte at +0x10+selector = 3: returns table[3] = 0x1234
type M3TBL 0x40
  set 0xc 0x1234
  set 0x0 0x77
type M3CMP 0x100
  set 0x3c 0x2
  ptr 0x40 M3TBL
  set 0x48 0x300
func _PPCRuntimeCompilerGetOffsetInRegister
  arg 0 ptr M3CMP
  arg 1 pick 1
