# GetMaxIndex spec c: list = kind 12 (> 0xb: skips the switch, 97b82cf8) -> kind 2 (halfword 0x12 = 4, 97b82cc4) -> kind 6, 7, 9, 10 (counter compare blocks)
type FRGC5 0x20
  set 0x0 0x0a000000
type FRGC4 0x20
  set 0x0 0x09000000
  ptr 0x8 FRGC5
type FRGC3 0x20
  set 0x0 0x07000000
  ptr 0x8 FRGC4
type FRGC2 0x20
  set 0x0 0x02000000
  u16 0x12 4 4
  ptr 0x8 FRGC3
type FRGC1 0x20
  set 0x0 0x0c000000
  ptr 0x8 FRGC2
type FRGCCELL 0x10
  ptr 0x0 FRGC1
func _PPStreamChunkListGetMaxIndex
  arg 0 ptr FRGCCELL
