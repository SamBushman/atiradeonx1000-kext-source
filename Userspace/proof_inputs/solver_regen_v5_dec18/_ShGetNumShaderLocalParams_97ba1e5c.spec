# _ShGetNumShaderLocalParams block 97ba1e5c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc03689fd_N0 0xd0
  ptr 0x0 SRc03689fd_N1
type SRc03689fd_N1 0x400
  fnq 0xc 0 0x1
func _ShGetNumShaderLocalParams
  arg 0 ptr SRc03689fd_N0
  arg 1 pick 0x0
# CALLRET at 0x97ba1e48 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb8364 __ZN14TGenericLinker23getNumShaderLocalParamsE11EShLanguage returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
