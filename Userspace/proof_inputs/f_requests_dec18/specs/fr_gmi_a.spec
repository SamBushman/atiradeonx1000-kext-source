# GetMaxIndex (stock 97b82c3c), rz, normal-completion spec a (fork F, Dec 18): arg0 -> cell -> linked list (+8 next, byte +0 = kind): kind 8 (+0xc masked to 18 bits = 5) -> kind 0 (halfword +0x12 = 9) -> kind 5 (counter compare, 3rd node) -> kind 1 (+0xc = 7) -> end. Reaches 97b82cb8/cc4/ccc/ce0/ce8 and returns the maximum.
type FRG4 0x20
  set 0x0 0x01000000
  set 0xc 0x7
type FRG3 0x20
  set 0x0 0x05000000
  ptr 0x8 FRG4
type FRG2 0x20
  set 0x0 0x00000000
  u16 0x12 9 9
  ptr 0x8 FRG3
type FRG1 0x20
  set 0x0 0x08000000
  set 0xc 0x20005
  ptr 0x8 FRG2
type FRGCELL 0x10
  ptr 0x0 FRG1
func _PPStreamChunkListGetMaxIndex
  arg 0 ptr FRGCELL
