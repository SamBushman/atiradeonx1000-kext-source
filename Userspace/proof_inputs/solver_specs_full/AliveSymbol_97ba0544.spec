# AliveSymbol block 97ba0544: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AliveSymbol_97ba0544_N0 0x8
type SR_AliveSymbol_97ba0544_N1 0x40
  set 0x34 0xa0a0a0a0
  set 0x38 0xa0a0a0a0
func AliveSymbol
  arg 0 ptr SR_AliveSymbol_97ba0544_N0
  arg 1 ptr SR_AliveSymbol_97ba0544_N1
# CALLRET at 0x97ba0534 returns 0xa0a0a0a0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xa0a0a0a0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
