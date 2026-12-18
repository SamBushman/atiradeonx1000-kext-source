# AliveSymbol block 97ba0544: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AliveSymbol_97ba0544_N0 0x400
  set 0x34 0xa0a0a0a0
type SR_AliveSymbol_97ba0544_N1 0x400
  ptr 0x0 SR_AliveSymbol_97ba0544_N2
type SR_AliveSymbol_97ba0544_N2 0x400
  fnq 0x44 0 0xa0a0a0a0
func AliveSymbol
  arg 0 ptr SR_AliveSymbol_97ba0544_N1
  arg 1 ptr SR_AliveSymbol_97ba0544_N0
# CALLRET at 0x97ba0534 returns 0xa0a0a0a0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xa0a0a0a0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
