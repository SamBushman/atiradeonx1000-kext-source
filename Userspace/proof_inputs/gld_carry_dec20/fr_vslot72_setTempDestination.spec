type MA_REC 0x1000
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
func R520MachineAssembler__vslot72_setTempDestination
  arg 0 ptr R520_THIS
  arg 1 pick 0 1
  arg 2 pick 0 1
  arg 3 ptr MA_INST
  arg 4 pick 0x00010002 0x1234abcd 0
