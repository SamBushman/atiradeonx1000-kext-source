# _RepifyConstantLoopSimple block 97c105f0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR9359be99_N0 0x8
type SR9359be99_N1 0x2c
  set 0x4 0x92929292
  set 0xc 0x15c9292
  set 0x1c 0x92929292
  set 0x20 0x9292
type SR9359be99_N2 0x400
  ptr 0x8 SR9359be99_N1
type SR9359be99_N3 0x400
  ptr 0x4 SR9359be99_N0
func _RepifyConstantLoopSimple
  arg 0 ptr SR9359be99_N3
  arg 1 ptr SR9359be99_N2
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c105e4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c085ec _HashSetNew returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c08840 _HashSetGet returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
