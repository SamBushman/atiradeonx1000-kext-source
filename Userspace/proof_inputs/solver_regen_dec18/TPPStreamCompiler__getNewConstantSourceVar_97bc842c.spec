# TPPStreamCompiler__getNewConstantSourceVar block 97bc842c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5928208b_N0 0x4c
  set 0x8 0x2020
type SR5928208b_N1 0x400
  set 0x10 0x20202020
  ptr 0x2c SR5928208b_N0
  ptr 0x68 SR5928208b_N0
  ptr 0x70 SR5928208b_N1
  set 0xc4 0x3
type SR5928208b_N2 0x400
  set 0x0 0x20202020
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR5928208b_N2
  arg 1 ptr SR5928208b_N1
  arg 2 pick 0x0
  arg 3 pick 0x40000
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=20 -0x4f=20 -0x4e=20 -0x4d=20 -0x4c=20 -0x4b=20 -0x4a=20 -0x49=20 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
