# _AddOpToJumpTable block 97c05f4c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdab01b11_N0 0x400
  set 0x4 0x10000
type SRdab01b11_N1 0x18
  set 0x8 0x12ca8fe
  set 0xc 0x100
  ptr 0x10 SRdab01b11_N0
type SRdab01b11_N2 0x400
  set 0x0 0x12c0000
func _AddOpToJumpTable
  arg 0 ptr SRdab01b11_N2
  arg 1 ptr SRdab01b11_N1
# CALLRET at 0x97c05eb4 returns 0x40001202 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40001202   (import callees: force these returns in an interposed (imp) run)
