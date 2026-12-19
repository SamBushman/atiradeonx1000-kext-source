# ParseSymbol__ResolveOpenGLType block 97bba6cc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR15483b96_N0 0x1e8
  ptr 0x0 SR15483b96_N1
type SR15483b96_N1 0x400
  fnq 0x20 1 0x1
  fnq 0x2c 3 0x4
  fnq 0x34 2 0x1
  fnq 0x38 0 0x0
type SR15483b96_N2 0x400
  ptr 0xc SR15483b96_N0
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr SR15483b96_N2
# CALLRET at 0x97bba5e0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bba61c returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bba694 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bba6b0 returns 0x4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x4: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
