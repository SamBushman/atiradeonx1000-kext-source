# TPPStreamCompiler__getNewConstantSourceVar block 97bc841c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR72057348_N0 0x1c
  set 0x8 0x4040
type SR72057348_N1 0x8c
  ptr 0x68 SR72057348_N4
  ptr 0x70 SR72057348_N2
type SR72057348_N2 0x34
  set 0x10 0x40404040
  ptr 0x2c SR72057348_N0
type SR72057348_N3 0x400
  set 0x0 0x40404040
  set 0x4 0x80
type SR72057348_N4 0x400
  set 0x24 0x40000003
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR72057348_N3
  arg 1 ptr SR72057348_N1
  arg 3 pick 0x10000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=40 -0x4f=40 -0x4e=40 -0x4d=40 -0x4c=40 -0x4b=40 -0x4a=40 -0x49=40 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
