# TIntermediate__postProcess block 97b90404: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__postProcess_97b90404_N0 0x40
  set 0x2 0xfff00000
func TIntermediate__postProcess
  arg 1 ptr SR_TIntermediate__postProcess_97b90404_N0
# CALLRET at 0x97b903f8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
