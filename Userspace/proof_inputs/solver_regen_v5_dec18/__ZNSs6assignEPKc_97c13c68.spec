# __ZNSs6assignEPKc block 97c13c68: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR28ce6997_N0 0x400
type SR28ce6997_N1 0x400
type SR28ce6997_N2 0x400
  ptr 0x0 SR28ce6997_N0
func __ZNSs6assignEPKc
  arg 0 ptr SR28ce6997_N2
  arg 1 pick 0x40280000
# CALLRET at 0x97c13bc8 returns 0x1127ffff (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1127ffff   (import callees: force these returns in an interposed (imp) run)
