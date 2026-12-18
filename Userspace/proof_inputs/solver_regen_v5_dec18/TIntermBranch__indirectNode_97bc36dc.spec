# TIntermBranch__indirectNode block 97bc36dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRae3644fe_N0 0x400
  fnq 0x10 0 0x1
type SRae3644fe_N1 0x400
  ptr 0xc SRae3644fe_N2
type SRae3644fe_N2 0x400
  ptr 0x0 SRae3644fe_N0
func TIntermBranch__indirectNode
  arg 0 ptr SRae3644fe_N1
# CALLRET at 0x97bc36cc returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbb320 __ZN12ParseOperandD1Ev returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
