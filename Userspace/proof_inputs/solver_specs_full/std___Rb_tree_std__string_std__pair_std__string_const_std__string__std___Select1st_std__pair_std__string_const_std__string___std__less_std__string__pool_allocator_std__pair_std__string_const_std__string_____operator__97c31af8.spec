# std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_ block 97c31af8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRcc2ef57c_N0 0x400
  set 0x3 0x400075
  set 0x7 0xa000000
type SRcc2ef57c_N1 0x40
  set 0x2 0x4000
  set 0x6 0x4080000
func std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_
  arg 0 ptr SRcc2ef57c_N0
  arg 1 ptr SRcc2ef57c_N1
# CALLRET at 0x97c31aa8 returns 0xffe204 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZNSt8_Rb_treeISbIcSt11char_traitsIcE14pool_allocatorIcEESt4pairIKS4_S4_ESt10_Select1stIS7_ESt4lessIS4_ES2_IS7_EE7_M_copyEPSt13_Rb_tree_nodeIS7_ESG_:1:0xffe204   (import callees: force these returns in an interposed (imp) run)
