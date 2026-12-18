# _ShGetCompilerStats block 97ba2438: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetCompilerStats_97ba2438_N0 0x400
  set 0x8 0xa0a0a0a0
  set 0x24 0xa0a0a0a0
type SR__ShGetCompilerStats_97ba2438_N1 0x40
  ptr 0x0 SR__ShGetCompilerStats_97ba2438_N0
func _ShGetCompilerStats
  arg 0 ptr SR__ShGetCompilerStats_97ba2438_N1
# CALLRET at 0x97ba241c returns 0x40000a6c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40000a6c: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
