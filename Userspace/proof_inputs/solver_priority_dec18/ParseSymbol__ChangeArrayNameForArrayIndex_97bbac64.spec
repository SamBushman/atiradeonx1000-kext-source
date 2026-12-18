# ParseSymbol__ChangeArrayNameForArrayIndex block 97bbac64: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR52308c8a_N0 0x400
  set 0x0 0x5d000000
type SR52308c8a_N1 0x40
  ptr 0x14 SR52308c8a_N0
func ParseSymbol__ChangeArrayNameForArrayIndex
  arg 0 ptr SR52308c8a_N1
  arg 1 pick 0xffffffff
# CALLRET at 0x97bbab8c returns 0x40000900 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40000900   (import callees: force these returns in an interposed (imp) run)
