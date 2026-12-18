# _CPPversion block 97b8771c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__CPPversion_97b8771c_N0 0x400
  ptr 0x0 SR__CPPversion_97b8771c_N1
type SR__CPPversion_97b8771c_N1 0xb4
  ptr 0x20 SR__CPPversion_97b8771c_N2
  set 0x28 0x1010100
type SR__CPPversion_97b8771c_N2 0x400
  fnq 0x4 0 0xa
func _CPPversion
  arg 0 pick 0x0
gset SRD_a7b7c0a4 &SR__CPPversion_97b8771c_N0
# CALLRET at 0x97b876dc returns 0xa (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xa: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae600 _DecLineNumber returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae4cc _CPPErrorToInfoLog returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae5cc _IncLineNumber returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
