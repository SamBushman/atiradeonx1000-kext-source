# _ShGetCompilerPPStream block 97ba24ec: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa71b9ffb_N0 0x400
  fnq 0x28 1 0x0
type SRa71b9ffb_N1 0x400
  ptr 0x0 SRa71b9ffb_N3
type SRa71b9ffb_N2 0x400
  ptr 0x0 SRa71b9ffb_N0
type SRa71b9ffb_N3 0x400
  fnq 0x8 0 0x4000807c
func _ShGetCompilerPPStream
  arg 0 ptr SRa71b9ffb_N1
# CALLRET at 0x97ba24d0 returns 0x4000807c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SRa71b9ffb_N2: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
