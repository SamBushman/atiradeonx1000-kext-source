# TPPStreamCompiler__getNewConstantSourceVar block 97bc8400: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR997c4247_N0 0x74
  set 0x8 0x9292
type SR997c4247_N1 0x114
  ptr 0x68 SR997c4247_N4
  ptr 0x70 SR997c4247_N3
  set 0xc4 0x3
type SR997c4247_N2 0x400
  set 0x0 0x92929292
type SR997c4247_N3 0x400
  set 0x10 0x92929292
  ptr 0x2c SR997c4247_N0
type SR997c4247_N4 0x400
  set 0x24 0x8040
func TPPStreamCompiler__getNewConstantSourceVar
  arg 0 ptr SR997c4247_N2
  arg 1 ptr SR997c4247_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
# STACK-BYTES-NOT-NEEDED: the replayed path hits in the emulator under 8 stack fills (00/5a/a5/ff + 4 random); the below-SP bytes do not matter on this path
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb9878 __Z24GetPPStreamTypeForGLTypet returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
