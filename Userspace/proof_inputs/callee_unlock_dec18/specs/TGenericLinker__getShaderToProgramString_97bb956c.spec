# TGenericLinker__getShaderToProgramString block 97bb956c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdbec96f3_N0 0x400
func TGenericLinker__getShaderToProgramString
  arg 0 ptr SRdbec96f3_N0
  arg 1 pick 0x7c00b800
  arg 2 pick 0x1c00b800
  arg 3 pick 0xf400b800
  arg 4 pick 0x7c00b800
  arg 5 pick 0x7c00b800
  arg 6 pick 0x7c00b800
  arg 7 pick 0x7c00b800
# CALLRET at 0x97bb9468 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb955c returns 0xfc00b801 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x0,malloc:2:0xfc00b801   (import callees: force these returns in an interposed (imp) run)
