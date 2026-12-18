# _ShGetCompilerPPStream block 97ba24ec: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa71b9ffb_N0 0x400
  fnq 0x8 0 0x40004e1c
type SRa71b9ffb_N1 0x400
  fnq 0x28 1 0x0
type SRa71b9ffb_N2 0x40
  ptr 0x0 SRa71b9ffb_N0
func _ShGetCompilerPPStream
  arg 0 ptr SRa71b9ffb_N2
# CALLRET at 0x97ba24d0 returns 0x40004e1c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40004e1c: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
