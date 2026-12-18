# _ShGetPPStreamManager block 97ba2384: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR4db5a714_N0 0xd0
  ptr 0x0 SR4db5a714_N1
type SR4db5a714_N1 0x400
  fnq 0xc 0 0x1
func _ShGetPPStreamManager
  arg 0 ptr SR4db5a714_N0
  arg 1 pick 0x0
# CALLRET at 0x97ba2370 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb8678 __ZN14TGenericLinker18getPPStreamManagerE11EShLanguage returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
