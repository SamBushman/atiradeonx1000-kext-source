# _PPStreamChunkListCompare block 97bf1098: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamChunkListCompare_97bf1098_N0 0x400
  set 0x3 0x50000000
  set 0xb 0x80000000
type SR__PPStreamChunkListCompare_97bf1098_N1 0x40
  set 0x2 0x10000
  set 0xa 0x800000
func _PPStreamChunkListCompare
  arg 0 ptr SR__PPStreamChunkListCompare_97bf1098_N0
  arg 1 ptr SR__PPStreamChunkListCompare_97bf1098_N1
# CALLRET at 0x97bf1078 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bf0e10 _PPStreamChunkCompare returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
