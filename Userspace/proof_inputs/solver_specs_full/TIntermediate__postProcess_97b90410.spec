# TIntermediate__postProcess block 97b90410: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__postProcess_97b90410_N0 0x400
  set 0x1c 0x81818181
type SR_TIntermediate__postProcess_97b90410_N1 0x40
  ptr 0x0 SR_TIntermediate__postProcess_97b90410_N0
func TIntermediate__postProcess
  arg 1 ptr SR_TIntermediate__postProcess_97b90410_N1
# CALLRET at 0x97b903f8 returns 0x4000ff2c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4000ff2c: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
