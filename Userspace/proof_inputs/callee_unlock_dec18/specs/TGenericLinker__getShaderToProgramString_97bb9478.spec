# TGenericLinker__getShaderToProgramString block 97bb9478: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR3f8c45f9_N0 0x400
func TGenericLinker__getShaderToProgramString
  arg 0 ptr SR3f8c45f9_N0
  arg 1 pick 0x2fd7f8a0
  arg 2 pick 0xafdff8a0
  arg 3 pick 0x2ffff984
  arg 4 pick 0xfdff8a0
  arg 5 pick 0xfdff8a0
  arg 6 pick 0xfdff8a0
  arg 7 pick 0xfdff880
# CALLRET at 0x97bb9468 returns 0x2fdff8a1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x2fdff8a1   (import callees: force these returns in an interposed (imp) run)
