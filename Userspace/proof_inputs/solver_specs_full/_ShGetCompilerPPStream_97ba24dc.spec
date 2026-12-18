# _ShGetCompilerPPStream block 97ba24dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRbe00aeba_N0 0x400
  fnq 0x8 0 0x2
type SRbe00aeba_N1 0x40
  ptr 0x0 SRbe00aeba_N0
func _ShGetCompilerPPStream
  arg 0 ptr SRbe00aeba_N1
# CALLRET at 0x97ba24d0 returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x2: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
