# _RepifyConstantLoopSimple block 97c105e8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRb6af6568_N0 0x18
  ptr 0x8 SRb6af6568_N1
type SRb6af6568_N1 0xc0
  set 0xc 0x15cc2c2
  set 0x1c 0xc2c2c2c2
  set 0x20 0xc2c2
type SRb6af6568_N2 0x400
  set 0x8 0xc2c2c2c2
type SRb6af6568_N3 0x400
  ptr 0x4 SRb6af6568_N2
func _RepifyConstantLoopSimple
  arg 0 ptr SRb6af6568_N3
  arg 1 ptr SRb6af6568_N0
  arg 2 pick 0x0
  arg 3 pick 0x0
# INTERNAL-CALLEE 0x97c085ec _HashSetNew returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c08840 _HashSetGet returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
