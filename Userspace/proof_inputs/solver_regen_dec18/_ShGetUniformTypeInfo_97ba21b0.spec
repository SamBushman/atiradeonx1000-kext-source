# _ShGetUniformTypeInfo block 97ba21b0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf52c9539_N0 0x10
  ptr 0x0 SRf52c9539_N1
type SRf52c9539_N1 0x400
  fnq 0xc 0 0x1
func _ShGetUniformTypeInfo
  arg 0 ptr SRf52c9539_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# CALLRET at 0x97ba21a4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
