# TGenericLinker__getPPStreamString block 97bb9220: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR40b913c9_N0 0x400
  set 0x34 0x802
func TGenericLinker__getPPStreamString
  arg 0 ptr SR40b913c9_N0
# CALLRET at 0x97bb91c4 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b82878 _PPStreamGetStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
