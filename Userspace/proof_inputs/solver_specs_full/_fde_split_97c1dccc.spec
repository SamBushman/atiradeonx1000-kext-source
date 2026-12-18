# _fde_split block 97c1dccc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__fde_split_97c1dccc_N0 0x400
  set 0x8 0x80808080
type SR__fde_split_97c1dccc_N1 0x40
  set 0x4 0x3
  set 0x8 0x80808080
  set 0xc 0x80808080
  set 0x10 0x80808080
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x97c1dc58 cell unknown
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x97c1dc58 cell unknown
func _fde_split
  arg 2 ptr SR__fde_split_97c1dccc_N1
  arg 3 ptr SR__fde_split_97c1dccc_N0
# CALLRET at 0x97c1dc58 returns 0x80000000,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x80000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
