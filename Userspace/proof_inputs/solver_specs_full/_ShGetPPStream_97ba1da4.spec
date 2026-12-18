# _ShGetPPStream block 97ba1da4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetPPStream_97ba1da4_N0 0x40
  set 0x2 0xfff80000
func _ShGetPPStream
  arg 0 ptr SR__ShGetPPStream_97ba1da4_N0
# CALLRET at 0x97ba1d88 returns 0x40000005 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40000005: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
