# __ZNSs6assignEPKc block 97c13c70: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSs6assignEPKc_97c13c70_N0 0x400
type SR___ZNSs6assignEPKc_97c13c70_N1 0x40
  set 0x2 0x420000
func __ZNSs6assignEPKc
  arg 0 ptr SR___ZNSs6assignEPKc_97c13c70_N1
  arg 1 ptr SR___ZNSs6assignEPKc_97c13c70_N0
# CALLRET at 0x97c13bc8 returns 0x3fffefff (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x3fffefff   (import callees: force these returns in an interposed (imp) run)
