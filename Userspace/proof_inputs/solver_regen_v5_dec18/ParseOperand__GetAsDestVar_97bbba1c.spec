# ParseOperand__GetAsDestVar block 97bbba1c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR52e51c83_N0 0xc
  ptr 0x0 SR52e51c83_N2
type SR52e51c83_N1 0x3f0
  set 0x0 0x4000000
  set 0x14 0x2
type SR52e51c83_N2 0x400
  ptr 0x0 SR52e51c83_N1
type SR52e51c83_N3 0x400
func ParseOperand__GetAsDestVar
  arg 0 ptr SR52e51c83_N3
  arg 1 ptr SR52e51c83_N0
  arg 2 pick 0x0
# CALLRET at 0x97bbb7ec returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb81c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb830 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb978 returns 0x1,0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb991c __Z21GetScalerWidthForTypet returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbbd20 __ZNK12ParseOperand8IsMatrixEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbbd20 __ZNK12ParseOperand8IsMatrixEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbb7a0 __ZNK12ParseOperand14GetDirectIndexEj returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bbb7a0 __ZNK12ParseOperand14GetDirectIndexEj returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
