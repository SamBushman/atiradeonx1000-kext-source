# ParseOperand__isWriteable block 97bbbed4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_ParseOperand__isWriteable_97bbbed4_N0 0x40
  set 0x2 0xfee20000
  set 0x1e 0x84848484
func ParseOperand__isWriteable
  arg 0 ptr SR_ParseOperand__isWriteable_97bbbed4_N0
# CALLRET at 0x97bbbe5c returns 0x12 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x12: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
