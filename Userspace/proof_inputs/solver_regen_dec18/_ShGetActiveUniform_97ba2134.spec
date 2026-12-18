# _ShGetActiveUniform block 97ba2134: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa3e6039e_N0 0x400
  ptr 0x0 SRa3e6039e_N0
  fnq 0xc 0 0x1
func _ShGetActiveUniform
  arg 0 ptr SRa3e6039e_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
# CALLRET at 0x97ba2128 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
