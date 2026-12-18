# TPPStreamCompiler__getOperandAsSourceVar block 97bc8c2c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR7be521a5_N0 0x400
  set 0x18 0x8b560000
func TPPStreamCompiler__getOperandAsSourceVar
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 ptr SR7be521a5_N0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
  arg 7 pick 0x0
# CALLRET at 0x97bc8c5c returns 0x8000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZNK12ParseOperand14GetLogicalSizeEv:1:0x8000000   (import callees: force these returns in an interposed (imp) run)
