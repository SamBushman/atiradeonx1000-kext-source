type A17_0 0x7590
  randfill 0 0x7590 0x40000000
  u16 0x4624 0 3
  u16 0x4626 0 3
  u16 0x4628 0 3
  pick 0x7574 0 1 2 3 4 8 0x10 0x1701
type A17_1 0x40
  randfill 0 0x40 0x40000000
func _glGetFinalCombinerInputParameterfvNV_Exec
  arg 0 ptr A17_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A17_1
