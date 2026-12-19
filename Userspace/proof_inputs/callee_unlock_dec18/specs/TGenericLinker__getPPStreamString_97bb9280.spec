# TGenericLinker__getPPStreamString block 97bb9280: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRba56fb43_N0 0x400
func TGenericLinker__getPPStreamString
  arg 0 ptr SRba56fb43_N0
  arg 1 pick 0xd7f58001
  arg 2 pick 0xefe48001
  arg 3 pick 0xf5c58003
  arg 4 pick 0x77f58001
  arg 5 pick 0xb7f58001
  arg 6 pick 0x77f58001
  arg 7 pick 0xb7f58001
# CALLRET at 0x97bb91c4 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb9270 returns 0xf7f58002 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x0,malloc:2:0xf7f58002   (import callees: force these returns in an interposed (imp) run)
