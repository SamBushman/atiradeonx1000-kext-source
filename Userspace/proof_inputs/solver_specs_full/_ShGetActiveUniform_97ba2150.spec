# _ShGetActiveUniform block 97ba2150: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf2d16001_N0 0x400
  ptr 0x0 SRf2d16001_N1
type SRf2d16001_N1 0x40
  fnq 0xc 0 0x1
func _ShGetActiveUniform
  arg 0 ptr SRf2d16001_N0
# CALLRET at 0x97ba2128 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
