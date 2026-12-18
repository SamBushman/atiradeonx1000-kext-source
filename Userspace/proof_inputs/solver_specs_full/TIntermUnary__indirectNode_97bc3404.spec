# TIntermUnary__indirectNode block 97bc3404: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR44b9ed24_N0 0x1c4
  fnq 0x10 1 0x1
type SR44b9ed24_N1 0x5c
type SR44b9ed24_N2 0x400
  ptr 0x0 SR44b9ed24_N3
type SR44b9ed24_N3 0x40
  fnq 0x0 0 0x40008080
func TIntermUnary__indirectNode
  arg 0 ptr SR44b9ed24_N2
  arg 1 ptr SR44b9ed24_N1
# CALLRET at 0x97bc33dc returns 0x40008080 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40008080: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
