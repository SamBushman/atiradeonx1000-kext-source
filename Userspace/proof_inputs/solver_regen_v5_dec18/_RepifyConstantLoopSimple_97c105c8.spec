# _RepifyConstantLoopSimple block 97c105c8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe0f5c2ee_N0 0x1fc
  set 0xc 0x15c9292
type SRe0f5c2ee_N1 0x400
  set 0x8 0x92929292
type SRe0f5c2ee_N2 0x400
  ptr 0x8 SRe0f5c2ee_N0
type SRe0f5c2ee_N3 0x400
  ptr 0x4 SRe0f5c2ee_N1
func _RepifyConstantLoopSimple
  arg 0 ptr SRe0f5c2ee_N3
  arg 1 ptr SRe0f5c2ee_N2
  arg 2 pick 0x0
  arg 3 pick 0x0
# INTERNAL-CALLEE 0x97c085ec _HashSetNew returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
