# _ShGetLinkerPPStream block 97ba2488: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetLinkerPPStream_97ba2488_N0 0x40
  set 0x2 0xfff40000
func _ShGetLinkerPPStream
  arg 0 ptr SR__ShGetLinkerPPStream_97ba2488_N0
# CALLRET at 0x97ba247c returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
