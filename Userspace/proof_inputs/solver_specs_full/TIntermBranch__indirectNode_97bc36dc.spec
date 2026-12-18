# TIntermBranch__indirectNode block 97bc36dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRae3644fe_N0 0x400
  ptr 0xc SRae3644fe_N1
type SRae3644fe_N1 0x400
  ptr 0x0 SRae3644fe_N2
type SRae3644fe_N2 0x40
  fnq 0x10 0 0x20000
func TIntermBranch__indirectNode
  arg 0 ptr SRae3644fe_N0
# CALLRET at 0x97bc36cc returns 0x20000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x20000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
