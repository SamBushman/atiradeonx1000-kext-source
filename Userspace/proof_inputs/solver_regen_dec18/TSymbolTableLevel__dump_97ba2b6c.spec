# TSymbolTableLevel__dump block 97ba2b6c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRc50844ea_N0 0x400
  ptr 0x4 SRc50844ea_N1
type SRc50844ea_N1 0x400
  ptr 0x8 SRc50844ea_N1
func TSymbolTableLevel__dump
  arg 0 ptr SRc50844ea_N0
  arg 1 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=40 -0x1f=40 -0x1e=40 -0x1d=40 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
