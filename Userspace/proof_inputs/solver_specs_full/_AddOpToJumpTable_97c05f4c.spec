# _AddOpToJumpTable block 97c05f4c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__AddOpToJumpTable_97c05f4c_N0 0x400
  set 0x0 0x2
type SR__AddOpToJumpTable_97c05f4c_N1 0x10
  set 0x8 0x1e72951
type SR__AddOpToJumpTable_97c05f4c_N2 0x40
  set 0x2 0x8000000
  ptr 0x6 SR__AddOpToJumpTable_97c05f4c_N0
func _AddOpToJumpTable
  arg 0 ptr SR__AddOpToJumpTable_97c05f4c_N2
  arg 1 ptr SR__AddOpToJumpTable_97c05f4c_N1
# CALLRET at 0x97c05eb4 returns 0x4000268c (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x4000268c   (import callees: force these returns in an interposed (imp) run)
