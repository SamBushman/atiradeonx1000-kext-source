# _InterpreterLoadSource block 97bcd988: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRaadf8f09_N0 0x400
type SRaadf8f09_N1 0x400
  ptr 0x0 SRaadf8f09_N0
type SRaadf8f09_N2 0x400
  set 0x38 0x8804
  ptr 0x48 SRaadf8f09_N2
func _InterpreterLoadSource
  arg 0 ptr SRaadf8f09_N1
  arg 1 pick 0x81818181
  arg 2 pick 0x81818182
  arg 3 pick 0x81818181
  arg 4 pick 0x81858181
  arg 5 pick 0x85818181
  arg 6 pick 0x81818181
  arg 7 pick 0x81808181
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x40=00 +0x41=00 +0x42=00 +0x43=00 +0x44=00 +0x45=00 +0x46=00 +0x47=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
