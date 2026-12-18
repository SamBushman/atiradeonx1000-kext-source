# __ZNSs4_Rep9_S_createEmRKSaIcE block 97c16578: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func __ZNSs4_Rep9_S_createEmRKSaIcE
  arg 0 pick 0x25
  arg 1 pick 0x0
gset SRD_a7b7c0e4 0x4000bf94
gset SRD_a7b7c0e8 0x4000c00c
# CALLRET at 0x97c16554 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZNSt24__default_alloc_templateILb1ELi0EE9_S_refillEm:1:0x0   (import callees: force these returns in an interposed (imp) run)
