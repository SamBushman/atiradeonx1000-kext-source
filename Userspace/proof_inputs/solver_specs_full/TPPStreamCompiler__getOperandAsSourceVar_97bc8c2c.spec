# TPPStreamCompiler__getOperandAsSourceVar block 97bc8c2c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getOperandAsSourceVar_97bc8c2c_N0 0x40
  set 0x18 0x8b560000
func TPPStreamCompiler__getOperandAsSourceVar
  arg 2 ptr SR_TPPStreamCompiler__getOperandAsSourceVar_97bc8c2c_N0
# CALLRET at 0x97bc8c5c returns 0x20 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZNK12ParseOperand14GetLogicalSizeEv:1:0x20   (import callees: force these returns in an interposed (imp) run)
