# TIntermediate__parseConstTree block 97b9a300: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRce7e8578_N0 0xb4
  set 0x8 0x1002
  set 0xc 0x84
  set 0x18 0x8000008
  set 0x24 0x92
type SRce7e8578_N1 0x400
  fnq 0x8 0 0x0
type SRce7e8578_N2 0x400
  ptr 0x0 SRce7e8578_N1
type SRce7e8578_N3 0x400
  set 0x0 0x40100000
func TIntermediate__parseConstTree
  arg 0 ptr SRce7e8578_N3
  arg 2 ptr SRce7e8578_N2
  arg 3 pick 0x80880084
  arg 4 pick 0x85000000
  arg 5 pick 0x20
  arg 6 ptr SRce7e8578_N0
  arg 7 pick 0x18
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=92 -0x4f=92 -0x4e=00 -0x4d=00 -0x3c=92 -0x3b=92 -0x3a=92 -0x39=92 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
