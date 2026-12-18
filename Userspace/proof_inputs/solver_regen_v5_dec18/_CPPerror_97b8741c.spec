# _CPPerror block 97b8741c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__CPPerror_97b8741c_N0 0x400
  fnq 0x4 0 0x10b
  ptr 0x20 SR__CPPerror_97b8741c_N0
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x97b87448 cell 0x40004084
func _CPPerror
  arg 0 pick 0x0
gset SRD_a7b7c0a4 0x4000b014
# CALLRET at 0x97b873e4 returns 0x10b (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b87448 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x10b: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae874 _StoreStr returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
