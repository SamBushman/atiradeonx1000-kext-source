# ParseSymbol__SetParseTreeType block 97bba898: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR59187200_N0 0x10
type SR59187200_N1 0x40
  set 0x0 0x3fffffdc
  fnq 0x4 0 0x0
func ParseSymbol__SetParseTreeType
  arg 0 ptr SR59187200_N0
  arg 1 ptr SR59187200_N1
# CALLRET at 0x97bba884 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
