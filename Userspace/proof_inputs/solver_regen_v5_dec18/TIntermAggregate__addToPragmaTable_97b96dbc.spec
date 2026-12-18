# TIntermAggregate__addToPragmaTable block 97b96dbc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe018f5d1_N0 0x400
  set 0x4 0x80808080
type SRe018f5d1_N1 0x400
func TIntermAggregate__addToPragmaTable
  arg 0 ptr SRe018f5d1_N1
  arg 1 pick 0x0
# CALLRET at 0x97b96d68 returns 0x40002044 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d70 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b96d84 returns 0x40008302 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c17268 __Znwm returns *SRe018f5d1_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b9ff54 __Z22GetGlobalPoolAllocatorv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97ba0294 __ZN14TPoolAllocator8allocateEm returns 0x40008302: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c31a14 __ZNSt8_Rb_treeISbIcSt11char_traitsIcE14pool_allocatorIcEESt4pairIKS4_S4_ESt10_Select1stIS7_ESt4lessIS4_ES2_IS7_EEaSERKSD_ returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
