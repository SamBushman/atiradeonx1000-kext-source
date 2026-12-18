# TPPStreamCompiler__getOperandAsSourceVar block 97bc8c1c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR50c87266_N0 0x40
  set 0x18 0x14060000
func TPPStreamCompiler__getOperandAsSourceVar
  arg 2 ptr SR50c87266_N0
# CALLRET at 0x97bc8c5c returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZNK12ParseOperand14GetLogicalSizeEv:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
