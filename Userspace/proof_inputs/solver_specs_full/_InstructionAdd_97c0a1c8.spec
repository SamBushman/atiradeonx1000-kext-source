# _InstructionAdd block 97c0a1c8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InstructionAdd_97c0a1c8_N0 0x8
type SR__InstructionAdd_97c0a1c8_N1 0x40
  set 0x0 0x6d82b250
  set 0x4 0xa0a
func _InstructionAdd
  arg 1 ptr SR__InstructionAdd_97c0a1c8_N1
  arg 2 ptr SR__InstructionAdd_97c0a1c8_N0
# CALLRET at 0x97c0a0ec returns 0x45b49fae (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=realloc:1:0x45b49fae   (import callees: force these returns in an interposed (imp) run)
