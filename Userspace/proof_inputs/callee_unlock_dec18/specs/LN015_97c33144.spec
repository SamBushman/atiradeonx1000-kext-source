# LN015 block 97c33144: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_LN015_97c33144_N0 0x400
type SR_LN015_97c33144_N1 0x400
type SR_LN015_97c33144_N2 0x400
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag
  arg 0 ptr SR_LN015_97c33144_N1
  arg 1 ptr SR_LN015_97c33144_N2
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c33118 returns 0x400003f0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c3102c __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE4_Rep9_S_createEmRKS2_ returns *SR_LN015_97c33144_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
