# _AddConstantParam block 97c0b63c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR73f23a54_N0 0x400
  set 0xc 0x4110000
type SR73f23a54_N1 0x400
  ptr 0x0 SR73f23a54_N2
type SR73f23a54_N2 0x400
  ptr 0x8 SR73f23a54_N0
type SR73f23a54_N3 0x400
  ptr 0x10 SR73f23a54_N1
func _AddConstantParam
  arg 0 ptr SR73f23a54_N3
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x82008100
  arg 5 pick 0x810000
  arg 6 pick 0x1000000
  arg 7 pick 0x81820000
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
