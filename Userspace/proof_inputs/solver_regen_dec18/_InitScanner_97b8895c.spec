# _InitScanner block 97b8895c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _InitScanner
  arg 0 pick 0x0
# CALLRET at 0x97b8894c returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=InitCPP:1:0x1   (import callees: force these returns in an interposed (imp) run)
