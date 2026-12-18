# TGenericLinker__CollectUniformBindings block 97bb7580: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TGenericLinker__CollectUniformBindings_97bb7580_N0 0x40
  set 0x2c 0x10081
func TGenericLinker__CollectUniformBindings
  arg 0 ptr SR_TGenericLinker__CollectUniformBindings_97bb7580_N0
# CALLRET at 0x97bb74d0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb754c returns 0x4000bfa4 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb7574 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb758c returns 0x40003008 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol:1:0x0,_ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol:2:0x4000bfa4,_ZN16ParseSymbolTable10NextSymbolEP11ParseSymbol:3:0x40003008   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97bb727c __ZN14TGenericLinker30InsertUniformBindingFromSymbolEP11ParseSymboli returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
