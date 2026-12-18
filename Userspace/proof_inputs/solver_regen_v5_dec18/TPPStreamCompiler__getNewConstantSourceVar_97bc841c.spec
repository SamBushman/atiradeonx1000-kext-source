# TPPStreamCompiler__getNewConstantSourceVar block 97bc841c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR72057348_N0 0xcc
  set 0x8 0x2828
type SR72057348_N1 0x198
  set 0x24 0x2000003
type SR72057348_N2 0xc0
  ptr 0x68 SR72057348_N1
  ptr 0x70 SR72057348_N4
type SR72057348_N3 0x400
  set 0x0 0x28282828
  set 0x4 0x4000
type SR72057348_N4 0x400
  set 0x10 0x28282828
  ptr 0x2c SR72057348_N0
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR72057348_N3
  arg 1 ptr SR72057348_N2
  arg 2 pick 0x0
  arg 3 pick 0x2
  arg 4 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x50=28 -0x4f=28 -0x4e=28 -0x4d=28 -0x4c=28 -0x4b=28 -0x4a=28 -0x49=28 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb9878 __Z24GetPPStreamTypeForGLTypet returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
