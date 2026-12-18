# ParseOperand__isWriteable block 97bbbe68: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR18eafdbd_N0 0x400
  ptr 0x4 SR18eafdbd_N2
  fnq 0x24 0 0x0
type SR18eafdbd_N1 0x400
  set 0x0 0x3ffffff8
type SR18eafdbd_N2 0x40
  ptr 0x0 SR18eafdbd_N0
func ParseOperand__isWriteable
  arg 0 ptr SR18eafdbd_N1
# CALLRET at 0x97bbbe5c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
