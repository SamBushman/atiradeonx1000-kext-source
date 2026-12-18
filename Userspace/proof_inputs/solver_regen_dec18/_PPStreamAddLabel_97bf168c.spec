# _PPStreamAddLabel block 97bf168c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf02ec78c_N0 0x400
func _PPStreamAddLabel
  arg 0 ptr SRf02ec78c_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
# CALLRET at 0x97bf1670 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=calloc:1:*SRf02ec78c_N0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
