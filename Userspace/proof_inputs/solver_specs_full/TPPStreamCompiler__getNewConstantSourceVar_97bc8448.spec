# TPPStreamCompiler__getNewConstantSourceVar block 97bc8448: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N0 0x42
  set 0x0 0x4040404
  set 0x8 0x404
  ptr 0x1c SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N0
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N1 0x400
  set 0x66 0x4000
  set 0x6a 0xa00000
  set 0x6e 0x3fff
  set 0x72 0xfff00000
  set 0x82 0x10080040
  set 0xc6 0x30000
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N2 0x40
  set 0x0 0x4040404
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N2
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8448_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=04 -0x4f=04 -0x4e=04 -0x4d=04 -0x4c=04 -0x4b=04 -0x4a=04 -0x49=04 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
