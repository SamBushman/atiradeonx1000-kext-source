# BindingTable__AddSingleUniformReference block 97bb1330: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_BindingTable__AddSingleUniformReference_97bb1330_N0 0x40
func BindingTable__AddSingleUniformReference
  arg 0 ptr SR_BindingTable__AddSingleUniformReference_97bb1330_N0
  arg 1 ptr SR_BindingTable__AddSingleUniformReference_97bb1330_N0
  arg 2 pick 0x1
# CALLRET at 0x97bb131c returns 0x8b5e (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb0488 __ZNK7Binding13GetOpenGLTypeEv returns 0x8b5e: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
