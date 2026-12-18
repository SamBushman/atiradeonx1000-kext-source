# TSymbolTableLevel__dump block 97ba2b54: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1b2ad37e_N0 0x400
  ptr 0x0 SR1b2ad37e_N3
type SR1b2ad37e_N1 0x400
  ptr 0x4 SR1b2ad37e_N4
type SR1b2ad37e_N2 0x400
  ptr 0x18 SR1b2ad37e_N0
type SR1b2ad37e_N3 0xf8
  fnq 0x14 0 0x0
type SR1b2ad37e_N4 0x400
  ptr 0x8 SR1b2ad37e_N2
func TSymbolTableLevel__dump
  arg 0 ptr SR1b2ad37e_N1
  arg 1 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=08 -0x1f=08 -0x1e=08 -0x1d=08 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
