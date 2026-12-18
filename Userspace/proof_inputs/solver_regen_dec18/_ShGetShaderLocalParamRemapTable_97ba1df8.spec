# _ShGetShaderLocalParamRemapTable block 97ba1df8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe0ba3bc2_N0 0x1d4
  ptr 0x0 SRe0ba3bc2_N1
type SRe0ba3bc2_N1 0x400
  fnq 0xc 0 0x1
func _ShGetShaderLocalParamRemapTable
  arg 0 ptr SRe0ba3bc2_N0
  arg 1 pick 0x0
# CALLRET at 0x97ba1dec returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
