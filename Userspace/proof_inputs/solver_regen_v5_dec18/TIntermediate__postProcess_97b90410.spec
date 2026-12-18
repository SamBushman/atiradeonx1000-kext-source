# TIntermediate__postProcess block 97b90410: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRea66cc01_N0 0x400
  fnq 0x1c 0 0x4000ff2c
type SRea66cc01_N1 0x44
  ptr 0x0 SRea66cc01_N0
type SRea66cc01_N2 0x400
func TIntermediate__postProcess
  arg 0 pick 0x0
  arg 1 ptr SRea66cc01_N1
# CALLRET at 0x97b903f8 returns 0x4000ff2c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SRea66cc01_N2: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
