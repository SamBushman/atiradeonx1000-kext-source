# _ClearRegisterState block 97c0c8c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _ClearRegisterState
  arg 0 pick 0x0
# CALLRET at 0x97c0c898 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c089a8 _HashSetIteratorSetup returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c089c0 _HashSetIteratorNext returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c088f0 _HashSetRemove returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c089c0 _HashSetIteratorNext returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
