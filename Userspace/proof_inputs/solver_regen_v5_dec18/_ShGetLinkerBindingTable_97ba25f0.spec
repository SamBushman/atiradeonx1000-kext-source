# _ShGetLinkerBindingTable block 97ba25f0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SReea85cb4_N0 0x400
  ptr 0x0 SReea85cb4_N0
  fnq 0xc 0 0x1
func _ShGetLinkerBindingTable
  arg 0 ptr SReea85cb4_N0
# CALLRET at 0x97ba25e4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
