# ParseSymbolTable__ChangeChunk block 97bbe0d0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR45e5c56b_N0 0x400
  set 0x0 0x1010141
  ptr 0x8 SR45e5c56b_N2
type SR45e5c56b_N1 0x400
  ptr 0x0 SR45e5c56b_N0
type SR45e5c56b_N2 0x400
func ParseSymbolTable__ChangeChunk
  arg 0 ptr SR45e5c56b_N1
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# INTERNAL-CALLEE 0x97bba8c8 __ZN11ParseSymbol8SetChunkEP14_PPStreamChunk returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
