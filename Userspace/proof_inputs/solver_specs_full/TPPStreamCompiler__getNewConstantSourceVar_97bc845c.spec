# TPPStreamCompiler__getNewConstantSourceVar block 97bc845c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc845c_N0 0x400
  set 0x8 0xfdfd
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc845c_N1 0x400
  set 0x66 0x4000
  set 0x6a 0xfc020000
  set 0x6e 0x4000
  set 0x72 0x4e40000
  set 0xc6 0x30000
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc845c_N2 0x40
  set 0x2 0xfdfd0000
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc845c_N2
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc845c_N1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=fd -0x4f=fd -0x4e=fd -0x4d=fd -0x4c=fd -0x4b=fd -0x4a=fd -0x49=fd - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
