# ParseSymbol__ResolveOpenGLType block 97bba790: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa6bce431_N0 0x254
  ptr 0x0 SRa6bce431_N1
type SRa6bce431_N1 0x400
  fnq 0x20 1 0x2
  fnq 0x2c 2 0x1
  fnq 0x38 0 0x0
type SRa6bce431_N2 0x400
  ptr 0xc SRa6bce431_N0
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr SRa6bce431_N2
# CALLRET at 0x97bba5e0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bba61c returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bba750 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x2: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
