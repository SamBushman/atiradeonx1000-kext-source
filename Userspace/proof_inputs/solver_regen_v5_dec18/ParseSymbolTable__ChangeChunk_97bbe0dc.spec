# ParseSymbolTable__ChangeChunk block 97bbe0dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRb787c525_N0 0x400
  set 0x0 0x1010101
  ptr 0x8 SRb787c525_N1
type SRb787c525_N1 0x400
type SRb787c525_N2 0x400
  ptr 0x0 SRb787c525_N0
func ParseSymbolTable__ChangeChunk
  arg 0 ptr SRb787c525_N2
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# INTERNAL-CALLEE 0x97bba8c8 __ZN11ParseSymbol8SetChunkEP14_PPStreamChunk returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
