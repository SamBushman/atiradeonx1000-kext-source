# TGenericLinker__CollectUniformBindings block 97bb7580: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRcb1989d5_N0 0x400
type SRcb1989d5_N1 0x10c
  set 0x34 0x4
type SRcb1989d5_N2 0x400
  set 0x2c 0x20803
func TGenericLinker__CollectUniformBindings
  arg 0 ptr SRcb1989d5_N2
# CALLRET at 0x97bb74d0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb754c returns 0x4000dfa8 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb7574 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb758c returns 0x4000feb4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bbd7ac __ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbd7ac __ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol returns *SRcb1989d5_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbd7ac __ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol returns *SRcb1989d5_N1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb727c __ZN14TGenericLinker30InsertUniformBindingFromSymbolEP11ParseSymboli returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
