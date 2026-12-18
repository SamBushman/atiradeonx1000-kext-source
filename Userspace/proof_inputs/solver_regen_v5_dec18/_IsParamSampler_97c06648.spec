# _IsParamSampler block 97c06648: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__IsParamSampler_97c06648_N0 0x400
type SR__IsParamSampler_97c06648_N1 0x400
  set 0xc 0x10000
func _IsParamSampler
  arg 0 pick 0x2
  arg 1 pick 0x0
  arg 2 ptr SR__IsParamSampler_97c06648_N0
# CALLRET at 0x97c06634 returns 0x4000ffe0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b83ddc _PPStreamChunkListChunkAtIndex returns *SR__IsParamSampler_97c06648_N1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
