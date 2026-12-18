# ParseOperand__GetAsDestVar block 97bbba1c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_ParseOperand__GetAsDestVar_97bbba1c_N0 0x400
  set 0x0 0x4000000
type SR_ParseOperand__GetAsDestVar_97bbba1c_N1 0x28
  set 0x22 0x400028
type SR_ParseOperand__GetAsDestVar_97bbba1c_N2 0x40
  set 0x3 0x8000000
  set 0x23 0x2000000
func ParseOperand__GetAsDestVar
  arg 0 ptr SR_ParseOperand__GetAsDestVar_97bbba1c_N1
  arg 1 ptr SR_ParseOperand__GetAsDestVar_97bbba1c_N2
# CALLRET at 0x97bbb7ec returns 0x2 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb81c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb830 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97bbb978 returns 0x1,0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bb991c __Z21GetScalerWidthForTypet returns 0x2: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bbbd20 __ZNK12ParseOperand8IsMatrixEv returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bbbd20 __ZNK12ParseOperand8IsMatrixEv returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bbb7a0 __ZNK12ParseOperand14GetDirectIndexEj returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97bbb7a0 __ZNK12ParseOperand14GetDirectIndexEj returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
