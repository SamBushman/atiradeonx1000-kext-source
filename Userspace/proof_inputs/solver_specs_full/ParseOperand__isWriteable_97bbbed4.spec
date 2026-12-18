# ParseOperand__isWriteable block 97bbbed4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR99d18e40_N0 0x400
  ptr 0x0 SR99d18e40_N2
  fnq 0x24 0 0xd
type SR99d18e40_N1 0x400
  set 0x0 0x3ffffff4
type SR99d18e40_N2 0x40
  ptr 0x0 SR99d18e40_N0
func ParseOperand__isWriteable
  arg 0 ptr SR99d18e40_N1
# CALLRET at 0x97bbbe5c returns 0xd (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xd: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
