# _NewScopeInPool block 97b89fa8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__NewScopeInPool_97b89fa8_N0 0x400
func _NewScopeInPool
  arg 0 pick 0x90af4005
gset SRD_a7b7b03c 0x4
# CALLRET at 0x97b89f6c returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b887d4 _mem_Alloc returns *SR__NewScopeInPool_97b89fa8_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
