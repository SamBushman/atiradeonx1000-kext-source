# TIntermUnary__indirectNode block 97bc33fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5818c524_N0 0x17a
  ptr 0x0 SR5818c524_N2
# UNALIGNED-BASE 0x4000119a: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR5818c524_N1 0x400
type SR5818c524_N2 0x100
  fnq 0x10 1 0x0
type SR5818c524_N3 0x400
  fnq 0x0 0 0x0
type SR5818c524_N4 0x400
  ptr 0x0 SR5818c524_N3
  ptr 0x34 SR5818c524_N0
func TIntermUnary__indirectNode
  arg 0 ptr SR5818c524_N4
  arg 1 ptr SR5818c524_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
# CALLRET at 0x97bc33dc returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
