# TParseContext__constErrorCheck block 97b9af3c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe45f30fe_N0 0x400
  fnq 0x0 1 0x0
  fnq 0x44 0 0x0
type SRe45f30fe_N1 0x40
  ptr 0x0 SRe45f30fe_N0
func TParseContext__constErrorCheck
  arg 1 ptr SRe45f30fe_N1
# CALLRET at 0x97b9aef8 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
