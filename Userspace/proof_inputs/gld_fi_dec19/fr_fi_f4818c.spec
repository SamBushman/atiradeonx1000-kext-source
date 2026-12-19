# FORCED-ARM spec. FAULT: token buffer cap (translator+0x30) = 4 words with a real FITOK buffer; the opcode-0x6c path reserves more than 4, so _fpilReserveTokens (stock 0x3fbf0) must grow the buffer: realloc import returns 0 (imp rows return 0 for every import unless FNFUZZ_FAULT forces a value; no FNFUZZ_FAULT item set here) -> nonzero return -> 4818c. No patch.
# fragmentInstructionToIL (stock GLDriver 0x46e90) f4818c (fork F, Dec 19): FAULT: token buffer cap (translator+0x30) = 4 words with a real FITOK buffer; the opcode-0x6c path reserves more than 4, so _fpilReserveTokens (stock 0x3fbf0) must grow the buffer: realloc import returns 0 (imp rows return 0 for every import unless FNFUZZ_FAULT forces a value; no FNFUZZ_FAULT item set here) -> nonzero return -> 4818c. No patch.
type FIAUX 0x24
type FITOK 0x200
type FICONST 0x100
type FIMAL 0x400
type FIPROG 0x400
  set 0x50 0x1
  set 0x54 0x14
  set 0xa0 0x1b00000
  set 0xa4 0x0
  set 0xa8 0x0
  set 0xac 0x38
  set 0xb0 0x800000
  set 0xb4 0x0
  set 0xb8 0x800000
  set 0xbc 0x0
  set 0x1c0 0x10000000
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
  set 0x30 0x4
func fragmentInstructionToIL
  gptr @TR FITR 100
  gwatchp @TR 0x28 0 32
  gwatchp @TR - 0x20 2
  gwatchp @TR - 0x2c 2
  arg 0 ptr FITR
