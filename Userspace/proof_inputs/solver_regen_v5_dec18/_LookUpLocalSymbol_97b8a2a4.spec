# _LookUpLocalSymbol block 97b8a2a4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR119d6a60_N0 0x400
type SR119d6a60_N1 0x400
type SR119d6a60_N2 0x400
  ptr 0x14 SR119d6a60_N0
func _LookUpLocalSymbol
  arg 0 ptr SR119d6a60_N2
  arg 1 pick 0x0
gset SRD_a7b7c0ac &SR119d6a60_N1
# CALLRET at 0x97b8a258 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b8a284 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b85cac _GetReversedAtom returns *SR119d6a60_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b85cac _GetReversedAtom returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
