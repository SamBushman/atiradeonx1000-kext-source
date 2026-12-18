# TIntermBranch__indirectNode block 97bc36d8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR528fcc82_N0 0x400
  ptr 0x0 SR528fcc82_N2
type SR528fcc82_N1 0x400
  ptr 0xc SR528fcc82_N0
type SR528fcc82_N2 0x40
  fnq 0x10 0 0x80000
func TIntermBranch__indirectNode
  arg 0 ptr SR528fcc82_N1
# CALLRET at 0x97bc36cc returns 0x80000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x80000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
