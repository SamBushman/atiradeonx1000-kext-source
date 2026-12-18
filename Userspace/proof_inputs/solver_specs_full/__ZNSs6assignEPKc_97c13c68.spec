# __ZNSs6assignEPKc block 97c13c68: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSs6assignEPKc_97c13c68_N0 0x40
  set 0x1 0x800100
func __ZNSs6assignEPKc
  arg 0 ptr SR___ZNSs6assignEPKc_97c13c68_N0
  arg 1 pick 0x40414408
# CALLRET at 0x97c13bc8 returns 0x1ff943f (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1ff943f   (import callees: force these returns in an interposed (imp) run)
