# _ShGetCompilerSymbolTable block 97ba2654: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR51f1e684_N0 0x400
  fnq 0x30 1 0x0
type SR51f1e684_N1 0x400
  fnq 0x8 0 0x4000ffac
type SR51f1e684_N2 0x40
  ptr 0x0 SR51f1e684_N1
func _ShGetCompilerSymbolTable
  arg 0 ptr SR51f1e684_N2
# CALLRET at 0x97ba2638 returns 0x4000ffac (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4000ffac: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
