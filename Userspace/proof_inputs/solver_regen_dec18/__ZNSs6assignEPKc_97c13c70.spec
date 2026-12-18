# __ZNSs6assignEPKc block 97c13c70: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR3f0ed0e4_N0 0x400
type SR3f0ed0e4_N1 0x400
  ptr 0x0 SR3f0ed0e4_N0
func __ZNSs6assignEPKc
  arg 0 ptr SR3f0ed0e4_N1
  arg 1 pick 0x80000002
# CALLRET at 0x97c13bc8 returns 0x3ffffffc (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x3ffffffc   (import callees: force these returns in an interposed (imp) run)
