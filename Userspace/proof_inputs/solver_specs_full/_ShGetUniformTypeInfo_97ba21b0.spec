# _ShGetUniformTypeInfo block 97ba21b0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf52c9539_N0 0x400
  fnq 0xc 0 0x1
type SRf52c9539_N1 0x40
  ptr 0x0 SRf52c9539_N0
func _ShGetUniformTypeInfo
  arg 0 ptr SRf52c9539_N1
# CALLRET at 0x97ba21a4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
