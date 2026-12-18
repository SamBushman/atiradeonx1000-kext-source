# TIntermUnary__indirectNode block 97bc3408: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR4d0fa10f_N0 0x118
  fnq 0x10 1 0x1
  ptr 0xa0 SR4d0fa10f_N0
type SR4d0fa10f_N1 0x400
  fnq 0x0 0 0xa08080
# UNALIGNED-BASE 0x4000ff12: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR4d0fa10f_N2 0x5a
type SR4d0fa10f_N3 0x400
  ptr 0x0 SR4d0fa10f_N1
  ptr 0x34 SR4d0fa10f_N0
func TIntermUnary__indirectNode
  arg 0 ptr SR4d0fa10f_N3
  arg 1 ptr SR4d0fa10f_N2
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
# CALLRET at 0x97bc33dc returns 0xa08080 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xa08080: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbb320 __ZN12ParseOperandD1Ev returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
