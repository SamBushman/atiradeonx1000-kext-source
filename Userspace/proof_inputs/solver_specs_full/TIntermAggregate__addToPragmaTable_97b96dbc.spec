# TIntermAggregate__addToPragmaTable block 97b96dbc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func TIntermAggregate__addToPragmaTable
  arg 0 pick 0x3fffffc7
# CALLRET at 0x97b96d68 returns 0x40007000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d70 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d84 returns 0x40009001 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Znwm:1:0x40007000,_Z22GetGlobalPoolAllocatorv:1:0x0,_ZN14TPoolAllocator8allocateEm:1:0x40009001   (import callees: force these returns in an interposed (imp) run)
