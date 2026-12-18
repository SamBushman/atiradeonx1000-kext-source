# _uw_install_context_1 block 97c1b870: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _uw_install_context_1
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97c1b850 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=pthread_once:1:0x1   (import callees: force these returns in an interposed (imp) run)
