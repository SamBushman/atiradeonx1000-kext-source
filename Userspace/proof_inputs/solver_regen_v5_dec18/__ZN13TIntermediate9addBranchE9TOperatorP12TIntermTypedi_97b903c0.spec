# __ZN13TIntermediate9addBranchE9TOperatorP12TIntermTypedi block 97b903c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR79cc3d72_N0 0x400
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x0 cell 0x4000d0cc
func __ZN13TIntermediate9addBranchE9TOperatorP12TIntermTypedi
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
gset SRD_a7b7c0c0 0x4000d0c0
# CALLRET at 0x97b90388 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b9ff54 __Z22GetGlobalPoolAllocatorv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97ba0294 __ZN14TPoolAllocator8allocateEm returns *SR79cc3d72_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
