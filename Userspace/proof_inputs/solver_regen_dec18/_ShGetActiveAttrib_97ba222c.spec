# _ShGetActiveAttrib block 97ba222c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRd8bda6fd_N0 0x8
type SRd8bda6fd_N1 0x400
  ptr 0x0 SRd8bda6fd_N0
  fnq 0x4 0 0x1
func _ShGetActiveAttrib
  arg 0 ptr SRd8bda6fd_N1
# CALLRET at 0x97ba2220 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
