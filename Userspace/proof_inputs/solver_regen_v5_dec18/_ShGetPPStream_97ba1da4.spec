# _ShGetPPStream block 97ba1da4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetPPStream_97ba1da4_N0 0x400
  fnq 0x1c 1 0x0
type SR__ShGetPPStream_97ba1da4_N1 0x400
  ptr 0x0 SR__ShGetPPStream_97ba1da4_N0
type SR__ShGetPPStream_97ba1da4_N2 0x300
  ptr 0x0 SR__ShGetPPStream_97ba1da4_N3
type SR__ShGetPPStream_97ba1da4_N3 0x400
  fnq 0x8 0 0x4000221c
func _ShGetPPStream
  arg 0 ptr SR__ShGetPPStream_97ba1da4_N2
# CALLRET at 0x97ba1d88 returns 0x4000221c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SR__ShGetPPStream_97ba1da4_N1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
