# _RepifyConstantLoopSimple block 97c105f0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__RepifyConstantLoopSimple_97c105f0_N0 0x40
  set 0x3 0x400001
  set 0x7 0x4000000
func _RepifyConstantLoopSimple
  arg 0 ptr SR__RepifyConstantLoopSimple_97c105f0_N0
  arg 1 pick 0x3ffffffa
# CALLRET at 0x97c105e4 returns 0x40000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=HashSetGet:1:0x40000   (import callees: force these returns in an interposed (imp) run)
