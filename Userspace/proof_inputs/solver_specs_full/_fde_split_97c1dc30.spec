# _fde_split block 97c1dc30: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__fde_split_97c1dc30_N0 0x400
type SR__fde_split_97c1dc30_N1 0x40
  set 0x4 0x1400102
  set 0x8 0x10101010
  set 0xc 0x10101010
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x97c1dc58 cell unknown
func _fde_split
  arg 2 ptr SR__fde_split_97c1dc30_N1
  arg 3 ptr SR__fde_split_97c1dc30_N0
# CALLRET at 0x97c1dc58 returns 0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x80000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
