# _LookUpLocalSymbol block 97b8a298: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR6a49f117_N0 0x400
type SR6a49f117_N1 0x400
type SR6a49f117_N2 0x2dc
  ptr 0x4 SR6a49f117_N0
type SR6a49f117_N3 0x400
  ptr 0x14 SR6a49f117_N2
func _LookUpLocalSymbol
  arg 0 ptr SR6a49f117_N3
  arg 1 pick 0x0
gset SRD_a7b7c0ac &SR6a49f117_N1
# CALLRET at 0x97b8a258 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b8a284 returns 0x80000001,0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b85cac _GetReversedAtom returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b85cac _GetReversedAtom returns 0x80000001: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b85cac _GetReversedAtom returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
