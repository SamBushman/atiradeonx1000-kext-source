# ParseSymbol__SetParseTreeType block 97bba894: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_ParseSymbol__SetParseTreeType_97bba894_N0 0x400
  set 0x18 0xa0a0a0a
type SR_ParseSymbol__SetParseTreeType_97bba894_N1 0x40
  set 0x2 0xffe00000
func ParseSymbol__SetParseTreeType
  arg 0 ptr SR_ParseSymbol__SetParseTreeType_97bba894_N0
  arg 1 ptr SR_ParseSymbol__SetParseTreeType_97bba894_N1
# CALLRET at 0x97bba884 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
