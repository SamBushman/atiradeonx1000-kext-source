# _ShGetCompilerSymbolTable block 97ba2644: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR48ead7c5_N0 0x400
  ptr 0x0 SR48ead7c5_N1
type SR48ead7c5_N1 0x400
  fnq 0x8 0 0x1
func _ShGetCompilerSymbolTable
  arg 0 ptr SR48ead7c5_N0
# CALLRET at 0x97ba2638 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
