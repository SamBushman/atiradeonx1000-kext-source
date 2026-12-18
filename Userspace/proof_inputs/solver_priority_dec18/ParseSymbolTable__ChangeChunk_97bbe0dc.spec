# ParseSymbolTable__ChangeChunk block 97bbe0dc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRb787c525_N0 0x400
  set 0x0 0x1010101
  ptr 0x8 SRb787c525_N2
type SRb787c525_N1 0x400
  ptr 0x0 SRb787c525_N0
type SRb787c525_N2 0x40
  set 0x0 0x40040000
func ParseSymbolTable__ChangeChunk
  arg 0 ptr SRb787c525_N1
  arg 1 pick 0x40040000
# INTERNAL-CALLEE 0x97bba8c8 __ZN11ParseSymbol8SetChunkEP14_PPStreamChunk returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
