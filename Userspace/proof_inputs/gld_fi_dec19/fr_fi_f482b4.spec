# FORCED-ARM spec. FAULT: translator token pointer (+0x28) NULL and cap 0 so the first reserve in the opcode-0x0a path calls malloc, which returns 0 in imp rows (default for every import; no FNFUZZ_FAULT item set) -> nonzero return -> 482b4. No patch.
# fragmentInstructionToIL (stock GLDriver 0x46e90) f482b4 (fork F, Dec 19): FAULT: translator token pointer (+0x28) NULL and cap 0 so the first reserve in the opcode-0x0a path calls malloc, which returns 0 in imp rows (default for every import; no FNFUZZ_FAULT item set) -> nonzero return -> 482b4. No patch.
type FIAUX 0x24
type FITOK 0x200
type FICONST 0x100
type FIMAL 0x400
type FIPROG 0x400
  set 0x50 0x1
  set 0x54 0x14
  set 0xa0 0x20280000
  set 0xa4 0x0
  set 0xa8 0x0
  set 0xac 0x0
  set 0xb0 0x800000
  set 0xb4 0x0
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
  set 0x30 0x0
func fragmentInstructionToIL
  gptr @TR FITR 100
  gwatchp @TR - 0x20 2
  gwatchp @TR - 0x2c 2
  arg 0 ptr FITR
