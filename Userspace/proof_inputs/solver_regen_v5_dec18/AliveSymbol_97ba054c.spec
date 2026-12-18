# AliveSymbol block 97ba054c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AliveSymbol_97ba054c_N0 0x400
  ptr 0x0 SR_AliveSymbol_97ba054c_N1
type SR_AliveSymbol_97ba054c_N1 0x400
  fnq 0x44 0 0x1
type SR_AliveSymbol_97ba054c_N2 0x400
  set 0x34 0x1000000
func AliveSymbol
  arg 0 ptr SR_AliveSymbol_97ba054c_N0
  arg 1 ptr SR_AliveSymbol_97ba054c_N2
# CALLRET at 0x97ba0534 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
