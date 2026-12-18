# TIntermediate__parseConstTree block 97b9a2e8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__parseConstTree_97b9a2e8_N0 0x8
type SR_TIntermediate__parseConstTree_97b9a2e8_N1 0x400
  set 0x2 0xc1c10000
  set 0x6 0x1
  set 0x26 0xc10000
type SR_TIntermediate__parseConstTree_97b9a2e8_N2 0x400
type SR_TIntermediate__parseConstTree_97b9a2e8_N3 0x40
  ptr 0x0 SR_TIntermediate__parseConstTree_97b9a2e8_N0
func TIntermediate__parseConstTree
  arg 0 ptr SR_TIntermediate__parseConstTree_97b9a2e8_N2
  arg 2 ptr SR_TIntermediate__parseConstTree_97b9a2e8_N3
  arg 3 pick 0x8892828c
  arg 4 pick 0x8884a000
  arg 5 pick 0x891c1
  arg 6 ptr SR_TIntermediate__parseConstTree_97b9a2e8_N1
  arg 7 pick 0xa084a0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=c1 -0x4f=c1 -0x4e=00 -0x4d=81 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
