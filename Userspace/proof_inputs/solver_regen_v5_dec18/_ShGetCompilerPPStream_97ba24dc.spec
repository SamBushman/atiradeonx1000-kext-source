# _ShGetCompilerPPStream block 97ba24dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRbe00aeba_N0 0x400
  ptr 0x0 SRbe00aeba_N1
type SRbe00aeba_N1 0x400
  fnq 0x8 0 0x1
func _ShGetCompilerPPStream
  arg 0 ptr SRbe00aeba_N0
# CALLRET at 0x97ba24d0 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
