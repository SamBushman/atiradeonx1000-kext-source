# _PPStreamSortParamConstants block 97bf23d0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR76da36fa_N0 0x8
type SR76da36fa_N1 0x400
  set 0xc 0x110000
type SR76da36fa_N2 0x400
  ptr 0x8 SR76da36fa_N1
type SR76da36fa_N3 0x400
  ptr 0x0 SR76da36fa_N2
type SR76da36fa_N4 0x400
  ptr 0x10 SR76da36fa_N3
  ptr 0x14 SR76da36fa_N0
func _PPStreamSortParamConstants
  arg 0 ptr SR76da36fa_N4
# CALLRET at 0x97bf237c returns 0xfffffffe (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b82c3c _PPStreamChunkListGetMaxIndex returns 0xfffffffe: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bf1d8c _PPStreamRenumberOperandIndices returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bf1f10 _renumberParamArrayIndices returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
