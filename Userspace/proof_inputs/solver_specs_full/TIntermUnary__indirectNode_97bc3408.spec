# TIntermUnary__indirectNode block 97bc3408: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermUnary__indirectNode_97bc3408_N0 0x400
type SR_TIntermUnary__indirectNode_97bc3408_N1 0x400
type SR_TIntermUnary__indirectNode_97bc3408_N2 0x5d
type SR_TIntermUnary__indirectNode_97bc3408_N3 0x40
  ptr 0x0 SR_TIntermUnary__indirectNode_97bc3408_N1
  set 0x34 0x4000
func TIntermUnary__indirectNode
  arg 0 ptr SR_TIntermUnary__indirectNode_97bc3408_N3
  arg 1 ptr SR_TIntermUnary__indirectNode_97bc3408_N2
# CALLRET at 0x97bc33dc returns 0x400080 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x400080: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
