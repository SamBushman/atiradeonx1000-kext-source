# TPPStreamCompiler__getNewConstantSourceVar block 97bc842c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5928208b_N0 0x2b4
  set 0x8 0x4949
  set 0x10 0x49494949
  ptr 0x2c SR5928208b_N0
type SR5928208b_N1 0x400
  set 0x24 0xffff0003
type SR5928208b_N2 0xc0
  ptr 0x68 SR5928208b_N1
  ptr 0x70 SR5928208b_N0
type SR5928208b_N3 0x400
  set 0x0 0x49494949
  set 0x4 0x10003
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR5928208b_N3
  arg 1 ptr SR5928208b_N2
  arg 2 pick 0x0
  arg 3 pick 0x4000002
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=49 -0x4f=49 -0x4e=49 -0x4d=49 -0x4c=49 -0x4b=49 -0x4a=49 -0x49=49 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
