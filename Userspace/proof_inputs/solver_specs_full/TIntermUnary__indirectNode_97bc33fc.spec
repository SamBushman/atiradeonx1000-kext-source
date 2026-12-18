# TIntermUnary__indirectNode block 97bc33fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5818c524_N0 0x400
  fnq 0x10 1 0x0
type SR5818c524_N1 0x400
  fnq 0x0 0 0x404000
# UNALIGNED-BASE 0x4000d86a: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR5818c524_N2 0x5e
type SR5818c524_N3 0x40
  ptr 0x0 SR5818c524_N1
  set 0x34 0x807030
func TIntermUnary__indirectNode
  arg 0 ptr SR5818c524_N3
  arg 1 ptr SR5818c524_N2
# CALLRET at 0x97bc33dc returns 0x404000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x404000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
