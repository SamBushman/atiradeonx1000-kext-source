# _fde_split block 97c1dccc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__fde_split_97c1dccc_N0 0x400
  set 0x8 0x4040404
type SR__fde_split_97c1dccc_N1 0x400
  set 0x4 0x3
  set 0x8 0x4040404
  set 0xc 0x4040404
  set 0x10 0x4040404
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x97c1dc58 cell unknown
func _fde_split
  arg 0 pick 0x0
  arg 1 fnq 0 0x80000000
  arg 2 ptr SR__fde_split_97c1dccc_N1
  arg 3 ptr SR__fde_split_97c1dccc_N0
# CALLRET at 0x97c1dc58 returns 0x80000000,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x80000000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
