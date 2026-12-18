# ParseSymbol__ChangeArrayNameForArrayIndex block 97bbac64: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR52308c8a_N0 0x400
  set 0x14 0x40040100
func ParseSymbol__ChangeArrayNameForArrayIndex
  arg 0 ptr SR52308c8a_N0
  arg 1 pick 0xffffffff
  arg 2 pick 0x0
# CALLRET at 0x97bbab8c returns 0x40003d9d (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40003d9d   (import callees: force these returns in an interposed (imp) run)
