# TIntermediate__postProcess block 97b90410: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRea66cc01_N0 0x400
  fnq 0x1c 0 0x4000ff2c
type SRea66cc01_N1 0x40
  ptr 0x0 SRea66cc01_N0
func TIntermediate__postProcess
  arg 1 ptr SRea66cc01_N1
# CALLRET at 0x97b903f8 returns 0x4000ff2c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4000ff2c: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
