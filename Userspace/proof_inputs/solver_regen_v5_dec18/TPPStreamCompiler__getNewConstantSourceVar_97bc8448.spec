# TPPStreamCompiler__getNewConstantSourceVar block 97bc8448: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf3cb0f71_N0 0x8
type SRf3cb0f71_N1 0x80
  set 0x0 0x202
  set 0x10 0x2020202
  ptr 0x2c SRf3cb0f71_N0
type SRf3cb0f71_N2 0x400
  set 0x24 0x800003
type SRf3cb0f71_N3 0xc0
  ptr 0x68 SRf3cb0f71_N2
  ptr 0x70 SRf3cb0f71_N1
type SRf3cb0f71_N4 0x400
  set 0x0 0x2020202
  set 0x4 0x8000
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SRf3cb0f71_N4
  arg 1 ptr SRf3cb0f71_N3
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=02 -0x4f=02 -0x4e=02 -0x4d=02 -0x4c=02 -0x4b=02 -0x4a=02 -0x49=02 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb9878 __Z24GetPPStreamTypeForGLTypet returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
