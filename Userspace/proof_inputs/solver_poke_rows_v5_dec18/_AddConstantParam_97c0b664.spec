# _AddConstantParam block 97c0b664: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRfb8a0a46_N0 0x28
  set 0xc 0x4110000
type SRfb8a0a46_N1 0x400
  ptr 0x8 SRfb8a0a46_N0
type SRfb8a0a46_N2 0x400
  ptr 0x10 SRfb8a0a46_N3
type SRfb8a0a46_N3 0x400
  ptr 0x0 SRfb8a0a46_N1
func _AddConstantParam
  arg 0 ptr SRfb8a0a46_N2
  arg 1 pick 0x0
  arg 2 pick 0x1
  arg 3 pick 0x0
  arg 4 pick 0x80
  arg 5 pick 0x1800200
  arg 6 pick 0x82008200
  arg 7 pick 0x0
# CALLOUT 0x97c1e7e0 1 r3+0x78=0x0000000000000000   (call #1 to 0x97c1e7e0 stores these bytes at r3+0x78: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
