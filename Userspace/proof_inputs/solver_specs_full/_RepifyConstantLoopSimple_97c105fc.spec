# _RepifyConstantLoopSimple block 97c105fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__RepifyConstantLoopSimple_97c105fc_N0 0x41
  set 0xc 0x5
  set 0x10 0x5c808000
  set 0x1c 0x80
  set 0x20 0x80808000
  set 0x24 0x808000
type SR__RepifyConstantLoopSimple_97c105fc_N1 0x400
  set 0x7 0x400000
  set 0xb 0x3000000
type SR__RepifyConstantLoopSimple_97c105fc_N2 0x40
  set 0x3 0x400024
  ptr 0x7 SR__RepifyConstantLoopSimple_97c105fc_N0
func _RepifyConstantLoopSimple
  arg 0 ptr SR__RepifyConstantLoopSimple_97c105fc_N2
  arg 1 ptr SR__RepifyConstantLoopSimple_97c105fc_N1
# CALLRET at 0x97c105e4 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
