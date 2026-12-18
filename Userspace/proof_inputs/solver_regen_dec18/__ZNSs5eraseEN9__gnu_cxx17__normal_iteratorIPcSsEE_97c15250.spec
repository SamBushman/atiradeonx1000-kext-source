# __ZNSs5eraseEN9__gnu_cxx17__normal_iteratorIPcSsEE block 97c15250: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRbf91bc0a_N0 0x400
  ptr 0x0 SRbf91bc0a_N1
type SRbf91bc0a_N1 0x400
func __ZNSs5eraseEN9__gnu_cxx17__normal_iteratorIPcSsEE
  arg 0 pick 0x0
  arg 1 ptr SRbf91bc0a_N0
  arg 2 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x30=00 -0x2f=00 -0x2e=00 -0x2d=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# INTERNAL-CALLEE 0x97c13278 __ZNKSs9_M_ibeginEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c14150 __ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_S1_S1_ returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c13278 __ZNKSs9_M_ibeginEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
