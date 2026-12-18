# _PPStreamSortParamConstants block 97bf23d0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPStreamSortParamConstants_97bf23d0_N0 0x318
  set 0x1c 0x11
type SR__PPStreamSortParamConstants_97bf23d0_N1 0x400
  ptr 0x10 SR__PPStreamSortParamConstants_97bf23d0_N2
  ptr 0x14 SR__PPStreamSortParamConstants_97bf23d0_N0
type SR__PPStreamSortParamConstants_97bf23d0_N2 0x40
  set 0x0 0x40007ef2
func _PPStreamSortParamConstants
  arg 0 ptr SR__PPStreamSortParamConstants_97bf23d0_N1
# CALLRET at 0x97bf237c returns 0x6b8def2c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0x6b8def2c: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
