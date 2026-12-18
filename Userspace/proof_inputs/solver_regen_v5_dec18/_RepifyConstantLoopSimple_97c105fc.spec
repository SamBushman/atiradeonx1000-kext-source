# _RepifyConstantLoopSimple block 97c105fc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR613bbed7_N0 0x400
  set 0xc 0x15c9292
  set 0x1c 0x92929292
  set 0x20 0x9292
type SR613bbed7_N1 0x400
  ptr 0x4 SR613bbed7_N2
type SR613bbed7_N2 0x400
  set 0x8 0x92929292
type SR613bbed7_N3 0x400
  ptr 0x8 SR613bbed7_N0
func _RepifyConstantLoopSimple
  arg 0 ptr SR613bbed7_N1
  arg 1 ptr SR613bbed7_N3
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c105e4 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c085ec _HashSetNew returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c08840 _HashSetGet returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
