# _InterpreterLoadSource block 97bcda30: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x40000011: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InterpreterLoadSource_97bcda30_N0 0x400
  set 0x3 0x20000000
# UNALIGNED-BASE 0x400034cd: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__InterpreterLoadSource_97bcda30_N1 0x40
  set 0x3 0x43000000
func _InterpreterLoadSource
  arg 0 ptr SR__InterpreterLoadSource_97bcda30_N1
  arg 1 ptr SR__InterpreterLoadSource_97bcda30_N0
  arg 2 pick 0x81918190
  arg 3 pick 0x93c55d82
  arg 4 pick 0xe0802100
  arg 5 pick 0x29680
  arg 6 pick 0x83820181
  arg 7 pick 0x1088181
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): +0x24=00 +0x25=00 +0x26=00 +0x27=00 +0x2c=00 +0x2d=00 +0x40=0f +0x41=ff +0x42=ff +0x43=e8 +0x44=00 +0x45=00 +0x46=00 +0x47=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
