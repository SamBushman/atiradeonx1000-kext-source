# _PPStreamChunkListCompare block 97bf1088: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR6aecd73c_N0 0x400
  set 0x0 0x4010102
  set 0x8 0x1
type SR6aecd73c_N1 0x400
  set 0x0 0x1090180
  set 0x8 0x1
func _PPStreamChunkListCompare
  arg 0 ptr SR6aecd73c_N0
  arg 1 ptr SR6aecd73c_N1
# CALLRET at 0x97bf1078 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bf0e10 _PPStreamChunkCompare returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
