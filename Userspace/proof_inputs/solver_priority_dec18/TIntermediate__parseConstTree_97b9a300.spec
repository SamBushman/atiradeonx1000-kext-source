# TIntermediate__parseConstTree block 97b9a300: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRce7e8578_N0 0x400
  ptr 0x0 SRce7e8578_N1
type SRce7e8578_N1 0x400
  fnq 0x8 0 0x0
type SRce7e8578_N2 0x400
type SRce7e8578_N3 0x40
  set 0x24 0x24
func TIntermediate__parseConstTree
  arg 0 ptr SRce7e8578_N2
  arg 2 ptr SRce7e8578_N0
  arg 3 pick 0x818000
  arg 4 pick 0x90
  arg 5 pick 0x240000
  arg 6 ptr SRce7e8578_N3
  arg 7 pick 0x8000000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=24 -0x4f=24 -0x4e=01 -0x4d=80 -0x3c=24 -0x3b=24 -0x3a=24 -0x39=24 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
