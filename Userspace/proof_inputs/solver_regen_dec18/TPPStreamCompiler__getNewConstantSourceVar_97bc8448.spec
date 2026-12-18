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
# STACK-BYTES-NOT-NEEDED: the replay never reads these stack bytes before writing them (register-parameter home words are stored by the prologue first): not a dependency
# CALLRET at 0x97bc8394 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z24GetPPStreamTypeForGLTypet:1:0x0   (import callees: force these returns in an interposed (imp) run)
