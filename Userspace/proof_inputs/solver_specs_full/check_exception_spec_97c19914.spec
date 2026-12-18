# check_exception_spec block 97c19914: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_check_exception_spec_97c19914_N0 0x40
  set 0xc 0x1010101
func check_exception_spec
  arg 0 ptr SR_check_exception_spec_97c19914_N0
# CALLRET at 0x97c19908 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
