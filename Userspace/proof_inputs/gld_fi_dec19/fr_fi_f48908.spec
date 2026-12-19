# FORCED-ARM spec. PATCH: gset FIOP7E=0xe0000 (opcode-info table word0 of unused opcode 0x7e: class 0 -> class 7; stock 0x1db414 / f358 0x1e9f04) on BOTH images so the class-7 dispatch chain falls through every opcode compare (r25 != 0x4d) to 48908.
# fragmentInstructionToIL (stock GLDriver 0x46e90) f48908 (fork F, Dec 19): PATCH: gset FIOP7E=0xe0000 (opcode-info table word0 of unused opcode 0x7e: class 0 -> class 7; stock 0x1db414 / f358 0x1e9f04) on BOTH images so the class-7 dispatch chain falls through every opcode compare (r25 != 0x4d) to 48908.
type FIAUX 0x24
type FITOK 0x200
type FICONST 0x100
type FIMAL 0x400
type FIPROG 0x400
  set 0x50 0x1
  set 0x54 0x14
  set 0xa0 0x1f80000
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
gset FIOP7E 0xe0000
