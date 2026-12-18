# BindingTable__InsertSingleUniform block 97bb1270: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x4000000b: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR8315ac88_N0 0x400
type SR8315ac88_N1 0x400
  set 0x0 0x4040404
  set 0x14 0x800000
  set 0x18 0x80000000
  set 0x20 0x4040404
  set 0x30 0x4040404
func BindingTable__InsertSingleUniform
  arg 0 ptr SR8315ac88_N1
  arg 1 ptr SR8315ac88_N0
  arg 2 pick 0x1
# CALLRET at 0x97bb113c returns 0x80000000,0x80000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb115c returns 0x10,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb1188 returns 0x30003af9 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb11ac returns 0x4,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb11e0 returns 0x2000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bb1248 returns 0x8b60 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb0460 __ZNK7Binding11GetLocationEv returns 0x80000000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04c0 __ZNK7Binding14GetNextBindingEv returns 0x10: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0460 __ZNK7Binding11GetLocationEv returns 0x80000000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04c0 __ZNK7Binding14GetNextBindingEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04d0 __ZN7Binding14SetNextBindingEPS_ returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0468 __ZN7Binding11SetLocationEi returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb042c __ZNK7Binding7GetHashEj returns 0x30003af9: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04c8 __ZNK7Binding20GetNextBindingInHashEv returns 0x4: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04c8 __ZNK7Binding20GetNextBindingInHashEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb04d8 __ZN7Binding20SetNextBindingInHashEPS_ returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0478 __ZN7Binding14SetActiveIndexEi returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0450 __ZNK7Binding9IsBuiltInEv returns 0x2000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0498 __ZN7Binding15GetBindingSlotsEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb0488 __ZNK7Binding13GetOpenGLTypeEv returns 0x8b60: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
