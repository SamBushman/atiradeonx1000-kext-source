# _AddOpToJumpTable block 97c05f4c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdab01b11_N0 0x400
  set 0x0 0x2
type SRdab01b11_N1 0x400
  set 0x0 0x412c0000
type SRdab01b11_N2 0x10
  set 0x8 0x41308000
type SRdab01b11_N3 0x400
  set 0x0 0x2100
  ptr 0x4 SRdab01b11_N0
func _AddOpToJumpTable
  arg 0 ptr SRdab01b11_N1
  arg 1 ptr SRdab01b11_N2
# CALLRET at 0x97c05eb4 returns 0x4000eff0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:*SRdab01b11_N3   (import callees: force these returns in an interposed (imp) run)
