# FORCED-ARM spec. PATCH: gset FIFLAG=1 (fragmentOpcodeInfoFlagMask_001db344, stock 0x1db344 / f358 0x1e9e34, normally 8) on BOTH images; opcode 0x24 has table flags 1 (class 1) so (flags & mask) != 0 takes the skip arm 46f24 -> 48910 (error 3 set). Stock and rebuilt are patched identically.
# fragmentInstructionToIL (stock GLDriver 0x46e90) f46f24 (fork F, Dec 19): PATCH: gset FIFLAG=1 (fragmentOpcodeInfoFlagMask_001db344, stock 0x1db344 / f358 0x1e9e34, normally 8) on BOTH images; opcode 0x24 has table flags 1 (class 1) so (flags & mask) != 0 takes the skip arm 46f24 -> 48910 (error 3 set). Stock and rebuilt are patched identically.
type FIAUX 0x24
type FITOK 0x200
type FICONST 0x100
type FIMAL 0x400
type FIPROG 0x400
  set 0x50 0x1
  set 0x54 0x14
  set 0xa0 0x900000
  set 0xa4 0x0
  set 0xa8 0x0
  set 0xac 0x0
  set 0x180 0xc010000
  set 0x184 0
type FITR 0x40 share
  ptr 0x0 FIPROG
  set 0x4 0xffffffff
  set 0x8 0xffffffff
  set 0x14 0x0
  set 0x20 0x10
  ptr 0x34 FIAUX
  ptr 0xc FICONST
  ptr 0x28 FITOK
  set 0x30 0x80
func fragmentInstructionToIL
  gptr @TR FITR 100
  gwatchp @TR 0x28 0 32
  gwatchp @TR - 0x20 2
  gwatchp @TR - 0x2c 2
  arg 0 ptr FITR
gset FIFLAG 0x1
