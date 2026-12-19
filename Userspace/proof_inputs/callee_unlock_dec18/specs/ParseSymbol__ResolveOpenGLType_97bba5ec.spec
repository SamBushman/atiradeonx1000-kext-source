# ParseSymbol__ResolveOpenGLType block 97bba5ec: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR41542249_N0 0x400
  ptr 0xc SR41542249_N1
  fnq 0x38 0 0x1
type SR41542249_N1 0x400
  ptr 0x0 SR41542249_N0
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr SR41542249_N0
# CALLRET at 0x97bba5e0 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
