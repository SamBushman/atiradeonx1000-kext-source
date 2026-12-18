# TPPStreamCompiler__getNewConstantSourceVar block 97bc842c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N0 0xc0
  set 0x8 0x9191
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N1 0x400
  set 0x24 0xc00003
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N2 0x400
  set 0x10 0x91919191
  ptr 0x2c SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N0
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N3 0xc0
  ptr 0x68 SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N1
  ptr 0x70 SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N2
type SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N4 0x40
  set 0x0 0x91919191
  set 0x4 0x800083
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N4
  arg 1 ptr SR_TPPStreamCompiler__getNewConstantSourceV_97bc842c_N3
  arg 3 pick 0x1
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=91 -0x4f=91 -0x4e=91 -0x4d=91 -0x4c=91 -0x4b=91 -0x4a=91 -0x49=91 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
