# TPPStreamCompiler__getNewConstantSourceVar block 97bc8400: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR997c4247_N0 0x54
  set 0x8 0x404
type SR997c4247_N1 0x2c
type SR997c4247_N2 0x400
  set 0x24 0x20000040
  ptr 0x3c SR997c4247_N2
  ptr 0x44 SR997c4247_N3
  set 0x98 0x3
type SR997c4247_N3 0x400
  set 0x10 0x4040404
  ptr 0x2c SR997c4247_N0
type SR997c4247_N4 0x400
  set 0x0 0x4040404
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR997c4247_N4
  arg 1 ptr SR997c4247_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=04 -0x4f=04 -0x4e=04 -0x4d=04 -0x4c=04 -0x4b=04 -0x4a=04 -0x49=04 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
