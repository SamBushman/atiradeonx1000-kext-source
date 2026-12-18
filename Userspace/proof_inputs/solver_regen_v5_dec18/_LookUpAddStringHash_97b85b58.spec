# _LookUpAddStringHash block 97b85b58: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _LookUpAddStringHash
  arg 0 pick 0x0
  arg 1 pick 0x0
# CALLRET at 0x97b85b44 returns 0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8595c _FindHashLoc returns 0x80000000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b85a64 _IncreaseHashTableSize returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
