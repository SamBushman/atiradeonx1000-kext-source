# _ShGetLinkerShaderToProgramString block 97ba2540: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe7eafcc8_N0 0x400
  ptr 0x0 SRe7eafcc8_N1
type SRe7eafcc8_N1 0x400
  fnq 0xc 0 0x1
func _ShGetLinkerShaderToProgramString
  arg 0 ptr SRe7eafcc8_N0
# CALLRET at 0x97ba2530 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb935c __ZN14TGenericLinker24getShaderToProgramStringEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
