# _AddConstantParam block 97c0b5dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__AddConstantParam_97c0b5dc_N0 0x400
  set 0x0 0x4000000a
  set 0x10 0x4000
  set 0x14 0xa400e0
  set 0xb0 0x4110000
type SR__AddConstantParam_97c0b5dc_N1 0x40
  ptr 0x10 SR__AddConstantParam_97c0b5dc_N0
func _AddConstantParam
  arg 0 ptr SR__AddConstantParam_97c0b5dc_N1
  arg 2 pick 0x1
  arg 4 pick 0x80810084
  arg 5 pick 0x80e68000
  arg 6 pick 0x8200080
  arg 7 pick 0x200080
# CALLRET at 0x97c0b660 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
