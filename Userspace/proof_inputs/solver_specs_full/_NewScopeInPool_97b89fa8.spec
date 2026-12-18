# _NewScopeInPool block 97b89fa8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _NewScopeInPool
  arg 0 pick 0x3ee6304
gset SRD_a7b7b03c 0x40
# CALLRET at 0x97b89f6c returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=mem_Alloc:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
