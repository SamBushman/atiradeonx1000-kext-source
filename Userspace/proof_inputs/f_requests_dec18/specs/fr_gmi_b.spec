# GetMaxIndex spec b: list = kind 5 (r11=1 > r10=0 -> 97b82ce8) -> kind 11 (97b82cf0: returns 0 at once)
type FRGB2 0x20
  set 0x0 0x0b000000
type FRGB1 0x20
  set 0x0 0x05000000
  ptr 0x8 FRGB2
type FRGBCELL 0x10
  ptr 0x0 FRGB1
func _PPStreamChunkListGetMaxIndex
  arg 0 ptr FRGBCELL
