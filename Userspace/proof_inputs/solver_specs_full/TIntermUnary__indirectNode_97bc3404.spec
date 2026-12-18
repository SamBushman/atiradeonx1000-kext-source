# TIntermUnary__indirectNode block 97bc3404: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermUnary__indirectNode_97bc3404_N0 0x8
type SR_TIntermUnary__indirectNode_97bc3404_N1 0x3f8
type SR_TIntermUnary__indirectNode_97bc3404_N2 0x38a
type SR_TIntermUnary__indirectNode_97bc3404_N3 0x5a
type SR_TIntermUnary__indirectNode_97bc3404_N4 0x40
  ptr 0x0 SR_TIntermUnary__indirectNode_97bc3404_N2
  ptr 0x34 SR_TIntermUnary__indirectNode_97bc3404_N1
func TIntermUnary__indirectNode
  arg 0 ptr SR_TIntermUnary__indirectNode_97bc3404_N4
  arg 1 ptr SR_TIntermUnary__indirectNode_97bc3404_N3
# CALLRET at 0x97bc33dc returns 0x44008880 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x44008880: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
