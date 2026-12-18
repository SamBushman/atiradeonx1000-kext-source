# TSymbolTableLevel__dump block 97ba2b5c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRee251729_N0 0x400
  ptr 0x0 SRee251729_N3
type SRee251729_N1 0x400
  ptr 0x4 SRee251729_N4
type SRee251729_N2 0x400
  ptr 0x18 SRee251729_N0
type SRee251729_N3 0xf8
  fnq 0x14 0 0x0
type SRee251729_N4 0x400
  ptr 0x8 SRee251729_N2
func TSymbolTableLevel__dump
  arg 0 ptr SRee251729_N1
  arg 1 pick 0x0
# STACK-BYTES-NOT-NEEDED: the solver listed stack bytes it read, but the path replays and hits in the emulator under stack fills 00/5a/a5/ff with no unwritten-stack read: the bytes do not matter on this path
