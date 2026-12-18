# TIntermAggregate__addToPragmaTable block 97b96d88: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5cf5c873_N0 0x400
type SR5cf5c873_N1 0x400
func TIntermAggregate__addToPragmaTable
  arg 0 ptr SR5cf5c873_N1
  arg 1 pick 0x0
# CALLRET at 0x97b96d68 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Znwm:1:*SR5cf5c873_N0   (import callees: force these returns in an interposed (imp) run)
