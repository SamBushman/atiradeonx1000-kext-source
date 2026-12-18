# _ShGetLinkerBindingTable block 97ba25f4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe9c598ad_N0 0x400
  ptr 0x0 SRe9c598ad_N1
type SRe9c598ad_N1 0x400
  fnq 0xc 0 0x1
func _ShGetLinkerBindingTable
  arg 0 ptr SRe9c598ad_N0
# CALLRET at 0x97ba25e4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb965c __ZN14TGenericLinker14getTableStringEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
