# _InitAtomTable block 97b85ee8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InitAtomTable_97b85ee8_N0 0x400
type SR__InitAtomTable_97b85ee8_N1 0x40
  ptr 0x0 SR__InitAtomTable_97b85ee8_N0
func _InitAtomTable
  arg 0 ptr SR__InitAtomTable_97b85ee8_N1
  arg 1 pick 0x1
gset SRD_a7b7c0a4 0x4000b014
# CALLRET at 0x97b85dc8 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b85de0 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FORCED-ENTRY state (simulated differential): 4 of 8 guards on the way to block 97b85ee8 are violated by this state; it exercises the function, it does not reach the block
