# TIntermediate__parseConstTree block 97b9a2f4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TIntermediate__parseConstTree_97b9a2f4_N0 0x40
  set 0x0 0xb9b9b9b9
func TIntermediate__parseConstTree
  arg 2 ptr SR_TIntermediate__parseConstTree_97b9a2f4_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=b9 -0x4f=b9 -0x4e=b9 -0x4d=b9 -0x3c=b9 -0x3b=b9 -0x3a=b9 -0x39=b9 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# FORCED-ENTRY state (simulated differential): 1 of 2 guards on the way to block 97b9a2f4 are violated by this state; it exercises the function, it does not reach the block
