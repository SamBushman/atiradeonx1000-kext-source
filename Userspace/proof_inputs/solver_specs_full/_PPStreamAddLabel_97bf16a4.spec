# _PPStreamAddLabel block 97bf16a4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamAddLabel_97bf16a4_N0 0x40
func _PPStreamAddLabel
  arg 0 ptr SR__PPStreamAddLabel_97bf16a4_N0
# CALLRET at 0x97bf1670 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=calloc:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
