# _ShGetCompilerStats block 97ba2438: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRbc078348_N0 0x400
  ptr 0x0 SRbc078348_N2
type SRbc078348_N1 0x348
  ptr 0x0 SRbc078348_N2
type SRbc078348_N2 0x400
  fnq 0x8 0 0x40008038
  fnq 0x24 1 0x0
func _ShGetCompilerStats
  arg 0 ptr SRbc078348_N0
# CALLRET at 0x97ba241c returns 0x40008038 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SRbc078348_N1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
