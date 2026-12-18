# ParseOperand__isWriteable block 97bbbe68: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR18eafdbd_N0 0x400
  ptr 0x0 SR18eafdbd_N2
type SR18eafdbd_N1 0x400
  ptr 0x0 SR18eafdbd_N3
type SR18eafdbd_N2 0x88
  fnq 0x24 0 0x4
type SR18eafdbd_N3 0x400
  ptr 0xc SR18eafdbd_N0
func ParseOperand__isWriteable
  arg 0 ptr SR18eafdbd_N1
# CALLRET at 0x97bbbe5c returns 0x4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
