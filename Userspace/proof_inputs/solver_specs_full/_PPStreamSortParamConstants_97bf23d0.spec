# _PPStreamSortParamConstants block 97bf23d0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR76da36fa_N0 0x28
type SR76da36fa_N1 0x40
  set 0x10 0x40007ffa
  ptr 0x14 SR76da36fa_N0
func _PPStreamSortParamConstants
  arg 0 ptr SR76da36fa_N1
# CALLRET at 0x97bf237c returns 0x30809c40 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0x30809c40: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
