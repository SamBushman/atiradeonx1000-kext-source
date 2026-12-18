# _ShGetCompilerStats block 97ba2438: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRbc078348_N0 0x400
  fnq 0x24 1 0x0
type SRbc078348_N1 0x400
  ptr 0x0 SRbc078348_N2
type SRbc078348_N2 0x40
  fnq 0x8 0 0x40004830
func _ShGetCompilerStats
  arg 0 ptr SRbc078348_N1
# CALLRET at 0x97ba241c returns 0x40004830 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40004830: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
