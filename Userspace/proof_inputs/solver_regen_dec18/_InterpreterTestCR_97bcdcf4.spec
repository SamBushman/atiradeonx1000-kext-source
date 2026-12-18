# _InterpreterTestCR block 97bcdcf4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x400000a5: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SRb2399cf6_N0 0x400
func _InterpreterTestCR
  arg 0 ptr SRb2399cf6_N0
  arg 1 pick 0x1010101
  arg 2 pick 0x1010101
  arg 3 pick 0x1010101
  arg 4 pick 0x1010101
  arg 5 pick 0x1010102
  arg 6 pick 0x1010140
  arg 7 pick 0x1010101
  arg 8 pick 0x30000
  arg 10 pick 0xc010ffa0
