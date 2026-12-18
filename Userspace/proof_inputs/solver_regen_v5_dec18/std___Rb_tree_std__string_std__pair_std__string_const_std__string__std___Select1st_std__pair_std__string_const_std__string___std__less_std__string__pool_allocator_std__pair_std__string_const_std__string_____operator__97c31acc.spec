# std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_ block 97c31acc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR4de08945_N0 0x400
  set 0x4 0x2800000
type SR4de08945_N1 0x400
type SR4de08945_N2 0x14
  set 0x8 0x20000020
type SR4de08945_N3 0x400
  ptr 0x4 SR4de08945_N1
type SR4de08945_N4 0x3ec
  ptr 0x4 SR4de08945_N0
type SR4de08945_N5 0x400
  ptr 0x4 SR4de08945_N3
func std___Rb_tree_std__string_std__pair_std__string_const_std__string__std___Select1st_std__pair_std__string_const_std__string___std__less_std__string__pool_allocator_std__pair_std__string_const_std__string_____operator_
  arg 0 ptr SR4de08945_N5
  arg 1 ptr SR4de08945_N4
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
  arg 7 pick 0x0
# CALLRET at 0x97c31aa8 returns 0x40007fd8 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c31b2c __ZNSt8_Rb_treeISbIcSt11char_traitsIcE14pool_allocatorIcEESt4pairIKS4_S4_ESt10_Select1stIS7_ESt4lessIS4_ES2_IS7_EE7_M_copyEPSt13_Rb_tree_nodeIS7_ESG_ returns *SR4de08945_N2: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
