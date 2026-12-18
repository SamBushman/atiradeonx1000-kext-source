# AliveSymbol block 97ba054c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AliveSymbol_97ba054c_N0 0x400
  ptr 0x0 SR_AliveSymbol_97ba054c_N1
type SR_AliveSymbol_97ba054c_N1 0x400
  set 0x44 0x4040404
type SR_AliveSymbol_97ba054c_N2 0x40
func AliveSymbol
  arg 0 ptr SR_AliveSymbol_97ba054c_N0
  arg 1 ptr SR_AliveSymbol_97ba054c_N2
# CALLRET at 0x97ba0534 returns 0x8000000 (stubbed in the stock replay; the real callee decides in the differential)
