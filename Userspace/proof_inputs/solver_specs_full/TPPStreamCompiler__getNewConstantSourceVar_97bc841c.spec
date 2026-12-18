# TPPStreamCompiler__getNewConstantSourceVar block 97bc841c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc841c_N0 0xc8
  set 0x66 0x3fff
  set 0x6a 0xfff00000
  set 0x6e 0x4000
  set 0xbe 0xc1c1
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc841c_N1 0x400
  set 0x2 0xc1c10000
  set 0x6 0x130000
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc841c_N2 0x40
  set 0x8 0xc1c1
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc841c_N1
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc841c_N0
  arg 3 pick 0x8000
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=c1 -0x4f=c1 -0x4e=c1 -0x4d=c1 -0x4c=c1 -0x4b=c1 -0x4a=c1 -0x49=c1 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
