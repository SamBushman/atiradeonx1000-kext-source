# __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag block 97c33104: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe299d49d_N0 0x400
  set 0x0 0x40404040
type SRe299d49d_N1 0x400
  set 0x8 0x40404040
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 ptr SRe299d49d_N0
  arg 3 pick 0x0
gset SRD_a7b7ba14 &SRe299d49d_N1
# CALLRET at 0x97c330d4 returns 0x40404040 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b9ff54 __Z22GetGlobalPoolAllocatorv returns 0x40404040: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
