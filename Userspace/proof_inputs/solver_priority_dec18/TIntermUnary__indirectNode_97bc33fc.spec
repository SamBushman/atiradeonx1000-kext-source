# TIntermUnary__indirectNode block 97bc33fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x40000006: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR5818c524_N0 0x400
type SR5818c524_N1 0x7c
  ptr 0x0 SR5818c524_N4
  ptr 0x34 SR5818c524_N3
type SR5818c524_N2 0x400
  fnq 0x10 1 0x0
type SR5818c524_N3 0x400
  ptr 0x0 SR5818c524_N2
type SR5818c524_N4 0x40
  fnq 0x0 0 0x808080
func TIntermUnary__indirectNode
  arg 0 ptr SR5818c524_N1
  arg 1 ptr SR5818c524_N0
# CALLRET at 0x97bc33dc returns 0x808080 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x808080: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
