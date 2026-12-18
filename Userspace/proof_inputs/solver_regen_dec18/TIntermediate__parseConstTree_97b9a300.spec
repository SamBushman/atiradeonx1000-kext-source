# TIntermediate__parseConstTree block 97b9a300: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRce7e8578_N0 0xdc
  fnq 0x8 0 0x0
type SRce7e8578_N1 0x400
  set 0x4 0xbf000010
  set 0x8 0x2
  set 0x10 0xa000
  set 0x14 0x8000
  set 0x1c 0xa0
  set 0x24 0x2f
type SRce7e8578_N2 0x400
  set 0x0 0xd800b92f
type SRce7e8578_N3 0x400
  ptr 0x0 SRce7e8578_N0
func TIntermediate__parseConstTree
  arg 0 ptr SRce7e8578_N2
  arg 1 pick 0x0
  arg 2 ptr SRce7e8578_N3
  arg 3 pick 0x83028404
  arg 4 pick 0x20008282
  arg 5 pick 0xb2820000
  arg 6 ptr SRce7e8578_N1
  arg 7 pick 0x82a08084
# STACK-BYTES-NOT-NEEDED: the replayed path hits in the emulator under 8 stack fills (00/5a/a5/ff and 4 random); the solver-listed below-SP bytes do not matter on this path
