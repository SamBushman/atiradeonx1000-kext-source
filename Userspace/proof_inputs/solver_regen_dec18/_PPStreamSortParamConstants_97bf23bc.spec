# _PPStreamSortParamConstants block 97bf23bc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRd2e29132_N0 0x400
  ptr 0x8 SRd2e29132_N3
type SRd2e29132_N1 0x400
  ptr 0x0 SRd2e29132_N0
type SRd2e29132_N2 0x400
  ptr 0x10 SRd2e29132_N1
type SRd2e29132_N3 0x400
  set 0xc 0x110000
func _PPStreamSortParamConstants
  arg 0 ptr SRd2e29132_N2
# CALLRET at 0x97bf237c returns 0x8c6926ca (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0x8c6926ca: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bf1d8c _PPStreamRenumberOperandIndices returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
