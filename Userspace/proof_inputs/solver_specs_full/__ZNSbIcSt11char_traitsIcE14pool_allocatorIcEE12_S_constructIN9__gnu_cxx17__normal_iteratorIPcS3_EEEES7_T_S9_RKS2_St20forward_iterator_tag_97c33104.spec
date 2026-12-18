# __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag block 97c33104: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR___ZNSbIcSt11char_traitsIcE14pool_allocat_97c33104_N0 0x40
  set 0x0 0x40404040
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag
  arg 2 ptr SR___ZNSbIcSt11char_traitsIcE14pool_allocat_97c33104_N0
gset SRD_a7b7ba14 0x4000e010
# CALLRET at 0x97c330d4 returns 0x40404040 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_Z22GetGlobalPoolAllocatorv:1:0x40404040   (import callees: force these returns in an interposed (imp) run)
