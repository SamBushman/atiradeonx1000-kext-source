# TSymbolTableLevel__dump block 97ba2b5c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TSymbolTableLevel__dump_97ba2b5c_N0 0x8
  ptr 0x0 SR_TSymbolTableLevel__dump_97ba2b5c_N3
  ptr 0x4 SR_TSymbolTableLevel__dump_97ba2b5c_N1
type SR_TSymbolTableLevel__dump_97ba2b5c_N1 0x400
  ptr 0x0 SR_TSymbolTableLevel__dump_97ba2b5c_N1
  ptr 0x18 SR_TSymbolTableLevel__dump_97ba2b5c_N0
type SR_TSymbolTableLevel__dump_97ba2b5c_N2 0x400
  set 0x4 0x3ffffffc
type SR_TSymbolTableLevel__dump_97ba2b5c_N3 0x40
  set 0x14 0xbfbfbfbf
func TSymbolTableLevel__dump
  arg 0 ptr SR_TSymbolTableLevel__dump_97ba2b5c_N2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=bf -0x1f=bf -0x1e=bf -0x1d=bf - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
