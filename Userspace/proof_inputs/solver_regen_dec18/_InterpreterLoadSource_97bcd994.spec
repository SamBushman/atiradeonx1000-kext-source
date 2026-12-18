# _InterpreterLoadSource block 97bcd994: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRba72f263_N0 0x400
type SRba72f263_N1 0x400
  ptr 0x0 SRba72f263_N0
type SRba72f263_N2 0x400
  set 0x38 0x8804
  ptr 0x228 SRba72f263_N2
func _InterpreterLoadSource
  arg 0 ptr SRba72f263_N1
  arg 1 pick 0x81818181
  arg 2 pick 0x8181c182
  arg 3 pick 0x81818181
  arg 4 pick 0x8181a189
  arg 5 pick 0x28185
  arg 6 pick 0x81818181
  arg 7 pick 0x81818181
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x2c=00 +0x2d=00 +0x40=00 +0x41=00 +0x42=00 +0x43=00 +0x44=00 +0x45=00 +0x46=00 +0x47=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
