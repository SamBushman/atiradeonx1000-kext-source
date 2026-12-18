# TIntermBranch__indirectNode block 97bc36d8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR528fcc82_N0 0x400
  fnq 0x10 0 0x1
type SR528fcc82_N1 0x400
  ptr 0xc SR528fcc82_N2
type SR528fcc82_N2 0x400
  ptr 0x0 SR528fcc82_N0
func TIntermBranch__indirectNode
  arg 0 ptr SR528fcc82_N1
# CALLRET at 0x97bc36cc returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
