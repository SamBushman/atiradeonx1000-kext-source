# TIntermediate__parseConstTree block 97b9a300: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__parseConstTree_97b9a300_N0 0x400
  set 0x2 0x1800
  set 0x6 0x4000
  set 0xa 0x800000
  set 0xe 0x4000
  set 0x26 0xc30000
type SR_TIntermediate__parseConstTree_97b9a300_N1 0x400
  set 0x2 0x19000000
type SR_TIntermediate__parseConstTree_97b9a300_N2 0x40
  set 0x2 0x800000
func TIntermediate__parseConstTree
  arg 0 ptr SR_TIntermediate__parseConstTree_97b9a300_N1
  arg 2 ptr SR_TIntermediate__parseConstTree_97b9a300_N2
  arg 3 pick 0x94a0a0a0
  arg 4 pick 0xa0b0a084
  arg 5 pick 0xb0c4a0
  arg 6 ptr SR_TIntermediate__parseConstTree_97b9a300_N0
  arg 7 pick 0xa0a0a0a0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=c3 -0x4f=c3 -0x4e=01 -0x4d=81 -0x3c=c3 -0x3b=c3 -0x3a=c3 -0x39=c3 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
