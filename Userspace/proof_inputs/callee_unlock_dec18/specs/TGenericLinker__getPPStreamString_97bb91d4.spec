# TGenericLinker__getPPStreamString block 97bb91d4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa973935b_N0 0x400
func TGenericLinker__getPPStreamString
  arg 0 ptr SRa973935b_N0
  arg 1 pick 0x7bfff9a1
  arg 2 pick 0x7bfff9a1
  arg 3 pick 0xfffff931
  arg 4 pick 0xbbfff9a1
  arg 5 pick 0x7bfff9a1
  arg 6 pick 0x7bfff9a1
  arg 7 pick 0xbbfff980
# CALLRET at 0x97bb91c4 returns 0xfbfff9a2 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0xfbfff9a2   (import callees: force these returns in an interposed (imp) run)
