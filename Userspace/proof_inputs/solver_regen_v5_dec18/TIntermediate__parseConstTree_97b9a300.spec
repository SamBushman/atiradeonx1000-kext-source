# TIntermediate__parseConstTree block 97b9a300: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRce7e8578_N0 0x60
  fnq 0x8 0 0x0
type SRce7e8578_N1 0x74
  set 0x0 0x9100004a
type SRce7e8578_N2 0x400
  ptr 0x4 SRce7e8578_N0
  set 0xc 0xa0
  set 0x1c 0x8400
  set 0x24 0x90
type SRce7e8578_N3 0x400
  ptr 0x0 SRce7e8578_N0
func TIntermediate__parseConstTree
  arg 0 ptr SRce7e8578_N1
  arg 1 pick 0x0
  arg 2 ptr SRce7e8578_N3
  arg 3 pick 0x4840801
  arg 4 pick 0x2000
  arg 5 pick 0x4000000
  arg 6 ptr SRce7e8578_N2
  arg 7 pick 0x88840084
# STACK-BYTES-NOT-NEEDED: the replayed path hits in the emulator under 8 stack fills (00/5a/a5/ff + 4 random); the below-SP bytes do not matter on this path
