# TPPStreamCompiler__getNewConstantSourceVar block 97bc845c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1669b64c_N0 0x34
  set 0x8 0x202
type SR1669b64c_N1 0xc0
  ptr 0x68 SR1669b64c_N3
  ptr 0x70 SR1669b64c_N4
type SR1669b64c_N2 0x20c
  set 0x0 0x2020202
  set 0x4 0x23
type SR1669b64c_N3 0x100
  set 0x24 0x80000003
type SR1669b64c_N4 0x400
  set 0x10 0x2020202
  ptr 0x2c SR1669b64c_N0
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR1669b64c_N2
  arg 1 ptr SR1669b64c_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=02 -0x4f=02 -0x4e=02 -0x4d=02 -0x4c=02 -0x4b=02 -0x4a=02 -0x49=02 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97bc3778 __ZN22ConstantAllocationList11addConstantEiPbt returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
