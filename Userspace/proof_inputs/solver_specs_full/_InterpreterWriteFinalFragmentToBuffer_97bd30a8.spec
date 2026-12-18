# _InterpreterWriteFinalFragmentToBuffer block 97bd30a8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR14634531_N0 0x40
  set 0x0 0x3ffffa89
func _InterpreterWriteFinalFragmentToBuffer
  arg 0 ptr SR14634531_N0
# CALLRET at 0x97bd309c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=InterpreterRasterOpMachine_AlphaTest:1:0x0   (import callees: force these returns in an interposed (imp) run)
