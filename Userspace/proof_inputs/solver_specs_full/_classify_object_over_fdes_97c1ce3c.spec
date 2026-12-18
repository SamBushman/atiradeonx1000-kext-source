# _classify_object_over_fdes block 97c1ce3c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__classify_object_over_fdes_97c1ce3c_N0 0x100
  set 0x0 0xf4
  set 0xf8 0x40000
type SR__classify_object_over_fdes_97c1ce3c_N1 0x400
  ptr 0x0 SR__classify_object_over_fdes_97c1ce3c_N1
type SR__classify_object_over_fdes_97c1ce3c_N2 0x40
  set 0x14 0x48000080
func _classify_object_over_fdes
  arg 0 ptr SR__classify_object_over_fdes_97c1ce3c_N2
  arg 1 ptr SR__classify_object_over_fdes_97c1ce3c_N0
# CALLRET at 0x97c1ce30 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
