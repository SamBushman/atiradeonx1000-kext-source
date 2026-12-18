# TParseContext__constErrorCheck block 97b9af40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR597ca677_N0 0x8
  ptr 0x0 SR597ca677_N1
type SR597ca677_N1 0x400
  fnq 0x44 0 0x2
func TParseContext__constErrorCheck
  arg 0 pick 0x0
  arg 1 ptr SR597ca677_N0
# CALLRET at 0x97b9aef8 returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x2: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
