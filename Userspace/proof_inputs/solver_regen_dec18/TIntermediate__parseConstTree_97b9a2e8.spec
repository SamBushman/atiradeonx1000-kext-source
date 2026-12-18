# TIntermediate__parseConstTree block 97b9a2e8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR06abce6c_N0 0x400
  fnq 0x8 0 0x0
type SR06abce6c_N1 0x400
  set 0x0 0x4000
type SR06abce6c_N2 0x400
  set 0x10 0xa00000
  set 0x24 0x55
type SR06abce6c_N3 0x400
  ptr 0x0 SR06abce6c_N0
func TIntermediate__parseConstTree
  arg 0 ptr SR06abce6c_N1
  arg 1 pick 0x0
  arg 2 ptr SR06abce6c_N3
  arg 3 pick 0x84820001
  arg 4 pick 0xa08020a0
  arg 5 pick 0x814000
  arg 6 ptr SR06abce6c_N2
  arg 7 pick 0xa0100210
# STACK-BYTES-NOT-NEEDED: the replayed path hits in the emulator under 8 stack fills (00/5a/a5/ff and 4 random); the solver-listed below-SP bytes do not matter on this path
