# ParseSymbol__ChangeArrayNameForArrayIndex block 97bbac64: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_ParseSymbol__ChangeArrayNameForArrayInde_97bbac64_N0 0x40
  set 0x12 0x4001
  set 0x16 0x1080000
func ParseSymbol__ChangeArrayNameForArrayIndex
  arg 0 ptr SR_ParseSymbol__ChangeArrayNameForArrayInde_97bbac64_N0
  arg 1 pick 0xffffffff
# CALLRET at 0x97bbab8c returns 0x40001e97 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40001e97   (import callees: force these returns in an interposed (imp) run)
