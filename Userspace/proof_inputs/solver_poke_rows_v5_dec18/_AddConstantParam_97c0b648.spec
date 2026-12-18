# _AddConstantParam block 97c0b648: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc00a24ef_N0 0x400
  ptr 0x0 SRc00a24ef_N1
  set 0xc 0x4110000
type SRc00a24ef_N1 0x400
  ptr 0x8 SRc00a24ef_N0
type SRc00a24ef_N2 0x400
  ptr 0x10 SRc00a24ef_N0
func _AddConstantParam
  arg 0 ptr SRc00a24ef_N2
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x82008000
  arg 5 pick 0xa08080
  arg 6 pick 0x81828180
  arg 7 pick 0x8100a181
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
