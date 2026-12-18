# _InterpreterWriteFinalFragmentToBuffer block 97bd30a8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR14634531_N0 0x400
  set 0x3c 0xa0a0a001
type SR14634531_N1 0x400
  ptr 0x0 SR14634531_N2
type SR14634531_N2 0x400
func _InterpreterWriteFinalFragmentToBuffer
  arg 0 ptr SR14634531_N1
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
# CALLRET at 0x97bd309c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bd683c _InterpreterRasterOpMachine_AlphaTest returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
