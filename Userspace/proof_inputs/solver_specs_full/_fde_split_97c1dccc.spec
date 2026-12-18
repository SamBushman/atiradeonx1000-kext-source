# _fde_split block 97c1dccc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__fde_split_97c1dccc_N0 0x400
  set 0x8 0x80808080
type SR__fde_split_97c1dccc_N1 0x40
  set 0x6 0x38080
  set 0xa 0x80808080
  set 0xe 0x80808080
  set 0x12 0x80800000
func _fde_split
  arg 2 ptr SR__fde_split_97c1dccc_N1
  arg 3 ptr SR__fde_split_97c1dccc_N0
# CALLRET at 0x97c1dc58 returns 0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
