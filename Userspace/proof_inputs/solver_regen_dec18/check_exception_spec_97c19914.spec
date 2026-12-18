# check_exception_spec block 97c19914: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRd0749216_N0 0x400
  set 0xc 0x1010101
func check_exception_spec
  arg 0 ptr SRd0749216_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=01 -0x1f=01 -0x1e=01 -0x1d=01 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97c19908 returns 0x0,0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c19504 __Z12read_uleb128PKhPj returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c197c4 __Z15get_ttype_entryP16lsda_header_infoj returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c19818 __Z16get_adjusted_ptrPKSt9type_infoS1_PPv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c19504 __Z12read_uleb128PKhPj returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c197c4 __Z15get_ttype_entryP16lsda_header_infoj returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c19818 __Z16get_adjusted_ptrPKSt9type_infoS1_PPv returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
