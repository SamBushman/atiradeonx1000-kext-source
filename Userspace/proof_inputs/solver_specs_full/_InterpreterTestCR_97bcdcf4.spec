# _InterpreterTestCR block 97bcdcf4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InterpreterTestCR_97bcdcf4_N0 0x40
func _InterpreterTestCR
  arg 0 ptr SR__InterpreterTestCR_97bcdcf4_N0
  arg 1 pick 0x1010201
  arg 2 pick 0x1010101
  arg 3 pick 0x1010101
  arg 4 pick 0x1010101
  arg 5 pick 0x1010101
  arg 6 pick 0x1018001
  arg 7 pick 0x1800101
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x39=03 +0x40=c0 +0x41=10 +0x42=fc +0x43=80 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
