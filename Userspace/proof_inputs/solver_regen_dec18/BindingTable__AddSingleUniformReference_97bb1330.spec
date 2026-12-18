# BindingTable__AddSingleUniformReference block 97bb1330: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRebf69260_N0 0x400
func BindingTable__AddSingleUniformReference
  arg 0 ptr SRebf69260_N0
  arg 1 ptr SRebf69260_N0
  arg 2 pick 0x1
# CALLRET at 0x97bb131c returns 0x8b5d (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb0498 __ZN7Binding15GetBindingSlotsEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0488 __ZNK7Binding13GetOpenGLTypeEv returns 0x8b5d: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
