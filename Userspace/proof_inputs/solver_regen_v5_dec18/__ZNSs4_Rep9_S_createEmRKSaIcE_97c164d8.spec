# __ZNSs4_Rep9_S_createEmRKSaIcE block 97c164d8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc86a550c_N0 0x400
func __ZNSs4_Rep9_S_createEmRKSaIcE
  arg 0 pick 0x3e
  arg 1 pick 0x0
gset SRD_a7b7c0e8 &SRc86a550c_N0
# CALLRET at 0x97c164cc returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=getenv:1:0x1   (import callees: force these returns in an interposed (imp) run)
