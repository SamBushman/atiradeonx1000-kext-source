# _PPStreamSortParamConstants block 97bf23bc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamSortParamConstants_97bf23bc_N0 0x40
  set 0xe 0x4000
  set 0x12 0x58e00000
func _PPStreamSortParamConstants
  arg 0 ptr SR__PPStreamSortParamConstants_97bf23bc_N0
# CALLRET at 0x97bf237c returns 0xfffffffe (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0xfffffffe: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
