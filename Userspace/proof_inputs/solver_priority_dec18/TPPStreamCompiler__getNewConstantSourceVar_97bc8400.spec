# TPPStreamCompiler__getNewConstantSourceVar block 97bc8400: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR997c4247_N0 0xd0
  set 0x8 0xc1c1
  set 0x10 0xc1c1c1c1
  ptr 0x2c SR997c4247_N0
type SR997c4247_N1 0x400
  set 0x24 0xc2000003
type SR997c4247_N2 0xc0
  ptr 0x68 SR997c4247_N1
  ptr 0x70 SR997c4247_N0
type SR997c4247_N3 0x40
  set 0x0 0xc1c1c1c1
  set 0x4 0xb
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR997c4247_N3
  arg 1 ptr SR997c4247_N2
  arg 3 pick 0x2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=c1 -0x4f=c1 -0x4e=c1 -0x4d=c1 -0x4c=c1 -0x4b=c1 -0x4a=c1 -0x49=c1 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
