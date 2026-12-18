# TIntermUnary__indirectNode block 97bc3404: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR44b9ed24_N0 0x400
  ptr 0x0 SR44b9ed24_N2
type SR44b9ed24_N1 0x400
  ptr 0x0 SR44b9ed24_N3
  ptr 0x34 SR44b9ed24_N0
type SR44b9ed24_N2 0x8
  fnq 0x4 0 0x808080
type SR44b9ed24_N3 0x400
  fnq 0x0 0 0x808080
  fnq 0xc 1 0x1
type SR44b9ed24_N4 0x400
func TIntermUnary__indirectNode
  arg 0 ptr SR44b9ed24_N1
  arg 1 ptr SR44b9ed24_N4
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
# CALLRET at 0x97bc33dc returns 0x808080 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bc33f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x808080: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
