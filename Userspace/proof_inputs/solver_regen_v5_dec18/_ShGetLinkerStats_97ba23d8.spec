# _ShGetLinkerStats block 97ba23d8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR11032fd5_N0 0x400
  ptr 0x0 SR11032fd5_N1
type SR11032fd5_N1 0x400
  fnq 0xc 0 0x1
func _ShGetLinkerStats
  arg 0 ptr SR11032fd5_N0
# CALLRET at 0x97ba23c8 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb9098 __ZN14TGenericLinker14getStatsStringEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
