# ParseOperand__isWriteable block 97bbbed4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR99d18e40_N0 0x400
  ptr 0xc SR99d18e40_N3
type SR99d18e40_N1 0x400
  ptr 0x0 SR99d18e40_N0
type SR99d18e40_N2 0x400
  fnq 0x24 0 0xd
type SR99d18e40_N3 0x40
  ptr 0x0 SR99d18e40_N2
func ParseOperand__isWriteable
  arg 0 ptr SR99d18e40_N1
# CALLRET at 0x97bbbe5c returns 0xd (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xd: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
