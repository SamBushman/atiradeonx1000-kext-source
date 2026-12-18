# std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_ block 97c31af8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRcc2ef57c_N0 0xc
  set 0x4 0x8
type SRcc2ef57c_N1 0x10
  ptr 0x4 SRcc2ef57c_N0
type SRcc2ef57c_N2 0xd0
  set 0xc 0x8000
type SRcc2ef57c_N3 0x8
  ptr 0x4 SRcc2ef57c_N5
type SRcc2ef57c_N4 0x400
  ptr 0x0 SRcc2ef57c_N5
  ptr 0x4 SRcc2ef57c_N3
type SRcc2ef57c_N5 0x400
  ptr 0x4 SRcc2ef57c_N2
func std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_
  arg 0 ptr SRcc2ef57c_N4
  arg 1 ptr SRcc2ef57c_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
  arg 7 pick 0x0
# CALLRET at 0x97c31aa8 returns 0x4000fef4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c31b2c __ZNSt8_Rb_treeISbIcSt11char_traitsIcE14pool_allocatorIcEESt4pairIKS4_S4_ESt10_Select1stIS7_ESt4lessIS4_ES2_IS7_EE7_M_copyEPSt13_Rb_tree_nodeIS7_ESG_ returns *SRcc2ef57c_N5: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
