# _PPStreamSortParamConstants block 97bf23bc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x400077c1: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SRd2e29132_N0 0x40
  set 0xf 0x40005a
  set 0x13 0xc3000000
func _PPStreamSortParamConstants
  arg 0 ptr SRd2e29132_N0
# CALLRET at 0x97bf237c returns 0xfffffffe (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0xfffffffe: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
