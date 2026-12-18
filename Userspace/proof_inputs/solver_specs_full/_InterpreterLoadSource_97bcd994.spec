# _InterpreterLoadSource block 97bcd994: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__InterpreterLoadSource_97bcd994_N0 0x40
  set 0x2 0xf24f0000
func _InterpreterLoadSource
  arg 0 ptr SR__InterpreterLoadSource_97bcd994_N0
  arg 1 pick 0x81818181
  arg 2 pick 0x81818181
  arg 3 pick 0x81828181
  arg 4 pick 0x81818182
  arg 5 pick 0x28181
  arg 6 pick 0x81818181
  arg 7 pick 0x81818181
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x2c=00 +0x2d=00 +0x40=00 +0x41=00 +0x42=00 +0x43=00 +0x44=00 +0x45=00 +0x46=00 +0x47=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
