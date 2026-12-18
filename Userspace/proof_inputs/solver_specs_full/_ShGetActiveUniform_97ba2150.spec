# _ShGetActiveUniform block 97ba2150: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetActiveUniform_97ba2150_N0 0x40
func _ShGetActiveUniform
  arg 0 ptr SR__ShGetActiveUniform_97ba2150_N0
# CALLRET at 0x97ba2128 returns 0x1000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
