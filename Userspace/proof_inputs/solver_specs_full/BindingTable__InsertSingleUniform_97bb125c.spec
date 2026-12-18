# BindingTable__InsertSingleUniform block 97bb125c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_BindingTable__InsertSingleUniform_97bb125c_N0 0x8
type SR_BindingTable__InsertSingleUniform_97bb125c_N1 0x40
  set 0x0 0x80808080
  set 0x4 0x10001
  set 0x14 0x100d8
  set 0x18 0x2000000
  set 0x20 0x80808080
  set 0x30 0x80808080
func BindingTable__InsertSingleUniform
  arg 0 ptr SR_BindingTable__InsertSingleUniform_97bb125c_N1
  arg 1 ptr SR_BindingTable__InsertSingleUniform_97bb125c_N0
  arg 2 pick 0x1
# CALLRET at 0x97bb113c returns 0x80000000,0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb115c returns 0x20,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb1188 returns 0xf800003 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb11ac returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb11e0 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb1248 returns 0x8b5d (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb0460 __ZNK7Binding11GetLocationEv returns 0x80000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb04c0 __ZNK7Binding14GetNextBindingEv returns 0x20: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb0460 __ZNK7Binding11GetLocationEv returns 0x80000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb04c0 __ZNK7Binding14GetNextBindingEv returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb042c __ZNK7Binding7GetHashEj returns 0xf800003: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb04c8 __ZNK7Binding20GetNextBindingInHashEv returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb04c8 __ZNK7Binding20GetNextBindingInHashEv returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb0450 __ZNK7Binding9IsBuiltInEv returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bb0488 __ZNK7Binding13GetOpenGLTypeEv returns 0x8b5d: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
