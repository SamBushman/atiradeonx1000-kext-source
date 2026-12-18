# TIntermBranch__indirectNode block 97bc36d8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermBranch__indirectNode_97bc36d8_N0 0x40
  set 0xa 0x4000
  set 0xe 0xf7da0000
func TIntermBranch__indirectNode
  arg 0 ptr SR_TIntermBranch__indirectNode_97bc36d8_N0
# CALLRET at 0x97bc36cc returns 0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x80000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
