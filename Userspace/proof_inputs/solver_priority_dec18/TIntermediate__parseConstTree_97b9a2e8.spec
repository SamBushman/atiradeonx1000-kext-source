# TIntermediate__parseConstTree block 97b9a2e8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR06abce6c_N0 0x48
  fnq 0x8 0 0x0
type SR06abce6c_N1 0x400
  set 0x24 0x81
type SR06abce6c_N2 0x400
  set 0x0 0x8000
type SR06abce6c_N3 0x40
  ptr 0x0 SR06abce6c_N0
func TIntermediate__parseConstTree
  arg 0 ptr SR06abce6c_N2
  arg 2 ptr SR06abce6c_N3
  arg 3 pick 0x82880004
  arg 4 pick 0x880000
  arg 5 pick 0x82a000
  arg 6 ptr SR06abce6c_N1
  arg 7 pick 0xa0000400
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=81 -0x4f=81 -0x4e=01 -0x4d=90 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
