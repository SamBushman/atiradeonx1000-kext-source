# _ShGetCompilerSymbolTable block 97ba2654: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetCompilerSymbolTable_97ba2654_N0 0x400
  set 0x8 0x84848484
type SR__ShGetCompilerSymbolTable_97ba2654_N1 0x40
  ptr 0x0 SR__ShGetCompilerSymbolTable_97ba2654_N0
func _ShGetCompilerSymbolTable
  arg 0 ptr SR__ShGetCompilerSymbolTable_97ba2654_N1
# CALLRET at 0x97ba2638 returns 0x40006af9 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40006af9: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
