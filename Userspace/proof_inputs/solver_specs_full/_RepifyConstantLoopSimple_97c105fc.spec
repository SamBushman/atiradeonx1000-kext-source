# _RepifyConstantLoopSimple block 97c105fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__RepifyConstantLoopSimple_97c105fc_N0 0x400
  ptr 0x4 SR__RepifyConstantLoopSimple_97c105fc_N1
type SR__RepifyConstantLoopSimple_97c105fc_N1 0x400
  set 0x8 0x80808080
type SR__RepifyConstantLoopSimple_97c105fc_N2 0x40
  set 0x6 0x4000
  set 0xa 0xe3f10000
func _RepifyConstantLoopSimple
  arg 0 ptr SR__RepifyConstantLoopSimple_97c105fc_N0
  arg 1 ptr SR__RepifyConstantLoopSimple_97c105fc_N2
# CALLRET at 0x97c105e4 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=HashSetGet:1:0x0   (import callees: force these returns in an interposed (imp) run)
