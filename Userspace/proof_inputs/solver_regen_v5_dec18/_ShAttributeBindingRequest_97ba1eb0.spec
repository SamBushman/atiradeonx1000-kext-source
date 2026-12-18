# _ShAttributeBindingRequest block 97ba1eb0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR81592eb9_N0 0x400
  ptr 0x0 SR81592eb9_N1
type SR81592eb9_N1 0x400
  fnq 0xc 0 0x1
func _ShAttributeBindingRequest
  arg 0 ptr SR81592eb9_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
# CALLRET at 0x97ba1ea4 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
