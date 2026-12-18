# _InitScanner block 97b88990: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _InitScanner
  arg 0 pick 0x0
# CALLRET at 0x97b8894c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b86060 _InitCPP returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
