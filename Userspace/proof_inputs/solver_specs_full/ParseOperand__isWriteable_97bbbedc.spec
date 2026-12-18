# ParseOperand__isWriteable block 97bbbedc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR6cde4a17_N0 0x400
  fnq 0x24 0 0x34
type SR6cde4a17_N1 0x400
  ptr 0x0 SR6cde4a17_N2
type SR6cde4a17_N2 0x8
  ptr 0x4 SR6cde4a17_N0
type SR6cde4a17_N3 0x40
  ptr 0x0 SR6cde4a17_N0
  ptr 0x8 SR6cde4a17_N3
func ParseOperand__isWriteable
  arg 0 ptr SR6cde4a17_N1
# CALLRET at 0x97bbbe5c returns 0x34 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x34: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
