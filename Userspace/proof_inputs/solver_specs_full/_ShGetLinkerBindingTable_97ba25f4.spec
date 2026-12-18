# _ShGetLinkerBindingTable block 97ba25f4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe9c598ad_N0 0x400
  fnq 0xc 0 0x1
type SRe9c598ad_N1 0x40
  ptr 0x0 SRe9c598ad_N0
func _ShGetLinkerBindingTable
  arg 0 ptr SRe9c598ad_N1
# CALLRET at 0x97ba25e4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
