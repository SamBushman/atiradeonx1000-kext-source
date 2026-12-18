# _AddConstantParam block 97c0b654: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRd0a75985_N0 0x3d8
  set 0xc 0x4110000
type SRd0a75985_N1 0x400
  ptr 0x8 SRd0a75985_N0
type SRd0a75985_N2 0x400
  ptr 0x10 SRd0a75985_N3
type SRd0a75985_N3 0x400
  ptr 0x0 SRd0a75985_N1
func _AddConstantParam
  arg 0 ptr SRd0a75985_N2
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x40082
  arg 5 pick 0x81000080
  arg 6 pick 0x8818201
  arg 7 pick 0x2000001
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
