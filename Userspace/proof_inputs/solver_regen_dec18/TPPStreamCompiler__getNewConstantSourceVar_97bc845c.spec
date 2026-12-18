# TPPStreamCompiler__getNewConstantSourceVar block 97bc845c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1669b64c_N0 0x48
  set 0x8 0xa0a
type SR1669b64c_N1 0x44
  set 0x10 0xa0a0a0a
  ptr 0x2c SR1669b64c_N0
type SR1669b64c_N2 0x2d8
  set 0x0 0xa0a0a0a
type SR1669b64c_N3 0x400
  ptr 0x68 SR1669b64c_N4
  ptr 0x70 SR1669b64c_N1
  set 0xc4 0x3
type SR1669b64c_N4 0x400
  set 0x24 0x40000003
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR1669b64c_N2
  arg 1 ptr SR1669b64c_N3
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=0a -0x4f=0a -0x4e=0a -0x4d=0a -0x4c=0a -0x4b=0a -0x4a=0a -0x49=0a - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97bc3778 __ZN22ConstantAllocationList11addConstantEiPbt returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
