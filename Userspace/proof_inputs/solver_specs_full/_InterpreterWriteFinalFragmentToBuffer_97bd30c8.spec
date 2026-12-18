# _InterpreterWriteFinalFragmentToBuffer block 97bd30c8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InterpreterWriteFinalFragmentToBuffer_97bd30c8_N0 0x40
  set 0x0 0x3ffffa75
func _InterpreterWriteFinalFragmentToBuffer
  arg 0 ptr SR__InterpreterWriteFinalFragmentToBuffer_97bd30c8_N0
# CALLRET at 0x97bd30bc returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=InterpreterRasterOpMachine_DepthAndStencilTest:1:0x0   (import callees: force these returns in an interposed (imp) run)
