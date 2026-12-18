# _ShGetUniformTypeInfo block 97ba21c4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetUniformTypeInfo_97ba21c4_N0 0x40
  set 0x3 0xf8000000
func _ShGetUniformTypeInfo
  arg 0 ptr SR__ShGetUniformTypeInfo_97ba21c4_N0
# CALLRET at 0x97ba21a4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
