# _ShGetNumShaderLocalParams block 97ba1e54: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR35394daa_N0 0x400
  ptr 0x0 SR35394daa_N1
type SR35394daa_N1 0x400
  fnq 0xc 0 0x1
func _ShGetNumShaderLocalParams
  arg 0 ptr SR35394daa_N0
  arg 1 pick 0x0
# CALLRET at 0x97ba1e48 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
