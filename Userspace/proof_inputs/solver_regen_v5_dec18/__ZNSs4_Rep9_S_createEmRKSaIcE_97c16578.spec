# __ZNSs4_Rep9_S_createEmRKSaIcE block 97c16578: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR583e31ac_N0 0x78
type SR583e31ac_N1 0x400
  set 0x0 0x80002001
func __ZNSs4_Rep9_S_createEmRKSaIcE
  arg 0 pick 0x25
  arg 1 pick 0x0
gset SRD_a7b7c0e4 &SR583e31ac_N0
gset SRD_a7b7c0e8 &SR583e31ac_N1
# CALLRET at 0x97c16554 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c1785c __ZNSt24__default_alloc_templateILb1ELi0EE9_S_refillEm returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c12cc4 __ZSt17__throw_bad_allocv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
