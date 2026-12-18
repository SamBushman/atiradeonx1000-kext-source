# __ZNSsaSEPKc block 97c13ce4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func __ZNSsaSEPKc
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97c13ccc returns 0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x80000000   (import callees: force these returns in an interposed (imp) run)
