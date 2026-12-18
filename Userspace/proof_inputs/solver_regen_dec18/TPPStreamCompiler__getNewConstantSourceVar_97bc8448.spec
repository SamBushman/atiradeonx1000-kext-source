# TPPStreamCompiler__getNewConstantSourceVar block 97bc8448: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf3cb0f71_N0 0x8
  set 0x4 0x4040404
type SRf3cb0f71_N1 0x37c
  set 0x0 0x4040404
  set 0x4 0x404
type SRf3cb0f71_N2 0x2d8
  set 0x24 0x80ad00ff
type SRf3cb0f71_N3 0x400
  ptr 0x68 SRf3cb0f71_N2
  ptr 0x70 SRf3cb0f71_N4
  set 0xc4 0x3
type SRf3cb0f71_N4 0x400
  set 0x10 0x4040404
  ptr 0x2c SRf3cb0f71_N0
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SRf3cb0f71_N1
  arg 1 ptr SRf3cb0f71_N3
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=04 -0x4f=04 -0x4e=04 -0x4d=04 -0x4c=04 -0x4b=04 -0x4a=04 -0x49=04 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
