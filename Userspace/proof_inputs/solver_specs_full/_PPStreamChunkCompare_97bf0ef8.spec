# _PPStreamChunkCompare block 97bf0ef8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkCompare_97bf0ef8_N0 0x40
  set 0x0 0x3000000
func _PPStreamChunkCompare
  arg 0 ptr SR__PPStreamChunkCompare_97bf0ef8_N0
  arg 1 ptr SR__PPStreamChunkCompare_97bf0ef8_N0
# CALLRET at 0x97bf0edc returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=memcmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
