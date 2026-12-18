# __ZNSs6assignEPKc block 97c13be0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRb6418505_N0 0x400
func __ZNSs6assignEPKc
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97c13bc8 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:*SRb6418505_N0   (import callees: force these returns in an interposed (imp) run)
