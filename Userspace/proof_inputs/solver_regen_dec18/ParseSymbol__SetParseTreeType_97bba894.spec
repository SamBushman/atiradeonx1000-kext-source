# ParseSymbol__SetParseTreeType block 97bba894: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR50ae3e2b_N0 0x8
  ptr 0x4 SR50ae3e2b_N2
type SR50ae3e2b_N1 0x400
  ptr 0x0 SR50ae3e2b_N2
type SR50ae3e2b_N2 0x400
  fnq 0x38 0 0x1
func ParseSymbol__SetParseTreeType
  arg 0 ptr SR50ae3e2b_N0
  arg 1 ptr SR50ae3e2b_N1
# CALLRET at 0x97bba884 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
