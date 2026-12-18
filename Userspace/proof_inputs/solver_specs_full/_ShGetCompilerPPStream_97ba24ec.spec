# _ShGetCompilerPPStream block 97ba24ec: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetCompilerPPStream_97ba24ec_N0 0x400
  set 0x8 0x48484848
  set 0x18 0x48484848
type SR__ShGetCompilerPPStream_97ba24ec_N1 0x40
  ptr 0x0 SR__ShGetCompilerPPStream_97ba24ec_N0
func _ShGetCompilerPPStream
  arg 0 ptr SR__ShGetCompilerPPStream_97ba24ec_N1
# CALLRET at 0x97ba24d0 returns 0x400019aa (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x400019aa: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
