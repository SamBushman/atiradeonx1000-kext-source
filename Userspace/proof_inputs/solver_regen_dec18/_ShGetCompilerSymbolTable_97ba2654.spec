# _ShGetCompilerSymbolTable block 97ba2654: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR51f1e684_N0 0x400
  ptr 0x0 SR51f1e684_N2
type SR51f1e684_N1 0x400
  ptr 0x0 SR51f1e684_N3
type SR51f1e684_N2 0x400
  fnq 0x30 1 0x0
type SR51f1e684_N3 0x400
  fnq 0x8 0 0x40000098
func _ShGetCompilerSymbolTable
  arg 0 ptr SR51f1e684_N1
# CALLRET at 0x97ba2638 returns 0x40000098 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SR51f1e684_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
