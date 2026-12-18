# __ZN13TIntermediate9addBranchE9TOperatorP12TIntermTypedi block 97b903c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# INDIRECT-CALL-SLOT-NOT-FORCEABLE at 0x0 cell 0x4000d0cc
func __ZN13TIntermediate9addBranchE9TOperatorP12TIntermTypedi
gset SRD_a7b7c0c0 0x4000d0c0
# CALLRET at 0x97b90388 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
