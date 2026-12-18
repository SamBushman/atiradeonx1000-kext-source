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
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=08 -0x1f=08 -0x1e=08 -0x1d=08 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
