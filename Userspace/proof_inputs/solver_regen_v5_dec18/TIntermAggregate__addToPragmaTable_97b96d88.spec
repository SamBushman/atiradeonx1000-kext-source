# TIntermAggregate__addToPragmaTable block 97b96d88: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5cf5c873_N0 0x400
type SR5cf5c873_N1 0x400
func TIntermAggregate__addToPragmaTable
  arg 0 ptr SR5cf5c873_N1
  arg 1 pick 0x0
# CALLRET at 0x97b96d68 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c17268 __Znwm returns *SR5cf5c873_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b9ff54 __Z22GetGlobalPoolAllocatorv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97ba0294 __ZN14TPoolAllocator8allocateEm returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
