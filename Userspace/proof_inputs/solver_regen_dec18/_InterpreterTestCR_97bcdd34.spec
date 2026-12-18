# _InterpreterTestCR block 97bcdd34: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x4000009d: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR70ba2362_N0 0x400
func _InterpreterTestCR
  arg 0 ptr SR70ba2362_N0
  arg 1 pick 0x1010101
  arg 2 pick 0x1010101
  arg 3 pick 0x1010101
  arg 4 pick 0x1010101
  arg 5 pick 0x1010108
  arg 6 pick 0x1010110
  arg 7 pick 0x1010101
  arg 8 pick 0x60000
# STACKPOKE-SP +0x40 arg0-0xd7   (the word at entry-SP+0x40 is an offset from the SP to the node of argument 0: word = arg0 + D - SP)
