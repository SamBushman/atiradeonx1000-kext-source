# TIntermAggregate__addToPragmaTable block 97b96dbc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe018f5d1_N0 0x400
  set 0x4 0x80808080
type SRe018f5d1_N1 0x400
func TIntermAggregate__addToPragmaTable
  arg 0 ptr SRe018f5d1_N1
  arg 1 pick 0x0
# CALLRET at 0x97b96d68 returns 0x40002044 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d70 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d84 returns 0x40008302 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Znwm:1:*SRe018f5d1_N0,_Z22GetGlobalPoolAllocatorv:1:0x0,_ZN14TPoolAllocator8allocateEm:1:0x40008302   (import callees: force these returns in an interposed (imp) run)
