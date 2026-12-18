# _ShGetCompilerSymbolTable block 97ba2644: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetCompilerSymbolTable_97ba2644_N0 0x40
  set 0x3 0xf8000000
func _ShGetCompilerSymbolTable
  arg 0 ptr SR__ShGetCompilerSymbolTable_97ba2644_N0
# CALLRET at 0x97ba2638 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
