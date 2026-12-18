# _AddConstantParam block 97c0b648: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc00a24ef_N0 0x400
  ptr 0x10 SRc00a24ef_N2
type SRc00a24ef_N1 0x400
  ptr 0x8 SRc00a24ef_N3
type SRc00a24ef_N2 0x400
  ptr 0x0 SRc00a24ef_N1
type SRc00a24ef_N3 0x400
  set 0xc 0x84110000
func _AddConstantParam
  arg 0 ptr SRc00a24ef_N0
  arg 1 pick 0x4
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x80020080
  arg 5 pick 0x4b000000
  arg 6 pick 0x181
  arg 7 pick 0x1000000
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
