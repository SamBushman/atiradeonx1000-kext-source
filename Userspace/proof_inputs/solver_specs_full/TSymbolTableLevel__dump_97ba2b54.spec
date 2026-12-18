# TSymbolTableLevel__dump block 97ba2b54: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TSymbolTableLevel__dump_97ba2b54_N0 0x90
  set 0x14 0x84848484
  set 0x74 0x4000
  set 0x78 0x1e00000
type SR_TSymbolTableLevel__dump_97ba2b54_N1 0x400
  ptr 0x0 SR_TSymbolTableLevel__dump_97ba2b54_N0
  ptr 0x168 SR_TSymbolTableLevel__dump_97ba2b54_N1
type SR_TSymbolTableLevel__dump_97ba2b54_N2 0x40
  set 0x4 0x4000006e
func TSymbolTableLevel__dump
  arg 0 ptr SR_TSymbolTableLevel__dump_97ba2b54_N2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=84 -0x1f=84 -0x1e=84 -0x1d=84 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
