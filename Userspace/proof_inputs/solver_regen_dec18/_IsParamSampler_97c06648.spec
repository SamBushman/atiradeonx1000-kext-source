# _IsParamSampler block 97c06648: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__IsParamSampler_97c06648_N0 0x400
func _IsParamSampler
  arg 0 pick 0x2
  arg 2 ptr SR__IsParamSampler_97c06648_N0
# CALLRET at 0x97c06634 returns 0x4000ffe0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=PPStreamChunkListChunkAtIndex:1:0x4000ffe0   (import callees: force these returns in an interposed (imp) run)
