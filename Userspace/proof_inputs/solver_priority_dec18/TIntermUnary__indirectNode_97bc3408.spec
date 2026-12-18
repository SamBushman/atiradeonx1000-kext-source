# TIntermUnary__indirectNode block 97bc3408: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR4d0fa10f_N0 0x5c
type SR4d0fa10f_N1 0x5c
  ptr 0x0 SR4d0fa10f_N2
  set 0x34 0x48000100
  fnq 0x44 1 0x1
type SR4d0fa10f_N2 0x40
  fnq 0x0 0 0x40000134
func TIntermUnary__indirectNode
  arg 0 ptr SR4d0fa10f_N1
  arg 1 ptr SR4d0fa10f_N0
# CALLRET at 0x97bc33dc returns 0x40000134 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40000134: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
