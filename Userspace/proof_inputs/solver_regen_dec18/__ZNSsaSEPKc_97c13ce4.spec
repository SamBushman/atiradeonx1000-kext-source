# __ZNSsaSEPKc block 97c13ce4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSsaSEPKc_97c13ce4_N0 0x400
func __ZNSsaSEPKc
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97c13ccc returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:*SR___ZNSsaSEPKc_97c13ce4_N0   (import callees: force these returns in an interposed (imp) run)
