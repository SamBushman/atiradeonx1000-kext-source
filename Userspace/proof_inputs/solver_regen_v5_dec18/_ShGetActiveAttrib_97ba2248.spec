# _ShGetActiveAttrib block 97ba2248: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR725e8907_N0 0x10
  ptr 0x0 SR725e8907_N1
type SR725e8907_N1 0x400
  fnq 0xc 0 0x1
func _ShGetActiveAttrib
  arg 0 ptr SR725e8907_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
# CALLRET at 0x97ba2220 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb85bc __ZN14TGenericLinker15getActiveAttribEmlPlS0_PmPc returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
