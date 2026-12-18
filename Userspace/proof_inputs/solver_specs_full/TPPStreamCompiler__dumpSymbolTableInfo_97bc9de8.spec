# TPPStreamCompiler__dumpSymbolTableInfo block 97bc9de8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__dumpSymbolTableInfo_97bc9de8_N0 0x40
func TPPStreamCompiler__dumpSymbolTableInfo
  arg 0 ptr SR_TPPStreamCompiler__dumpSymbolTableInfo_97bc9de8_N0
  arg 1 pick 0x1
# CALLRET at 0x97bc9da0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN16ParseSymbolTable9GetStringEi:1:0x0   (import callees: force these returns in an interposed (imp) run)
