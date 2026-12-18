# __ZNSsaSEPKc block 97c13d6c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSsaSEPKc_97c13d6c_N0 0x400
type SR___ZNSsaSEPKc_97c13d6c_N1 0x400
  ptr 0x0 SR___ZNSsaSEPKc_97c13d6c_N0
func __ZNSsaSEPKc
  arg 0 ptr SR___ZNSsaSEPKc_97c13d6c_N1
  arg 1 pick 0x41df1000
# CALLRET at 0x97c13ccc returns 0x1df9afb (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1df9afb   (import callees: force these returns in an interposed (imp) run)
