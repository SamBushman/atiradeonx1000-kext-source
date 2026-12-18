# __ZNSsaSEPKc block 97c13d74: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSsaSEPKc_97c13d74_N0 0x40
func __ZNSsaSEPKc
  arg 0 ptr SR___ZNSsaSEPKc_97c13d74_N0
  arg 1 pick 0x5fedc140
# CALLRET at 0x97c13ccc returns 0x1fff49bd (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1fff49bd   (import callees: force these returns in an interposed (imp) run)
