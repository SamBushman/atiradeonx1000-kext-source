# TPPStreamCompiler__getNewConstantSourceVar block 97bc8400: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N0 0x2a
  set 0x8 0xfdfd
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N1 0xc8
  set 0x66 0x4000
  set 0x6a 0xff020000
  set 0x6e 0x4000
  set 0x72 0xffa80000
  set 0xbe 0xfd
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N2 0x40
  set 0x1 0xfdfd0000
  set 0x5 0x100000
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N2
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc8400_N1
  arg 3 pick 0x2
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=fd -0x4f=fd -0x4e=fd -0x4d=fd -0x4c=fd -0x4b=fd -0x4a=fd -0x49=fd - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
