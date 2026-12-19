# LN008 block 97c31af8: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_LN008_97c31af8_N0 0xc
  set 0x4 0x8
type SR_LN008_97c31af8_N1 0x10
  ptr 0x4 SR_LN008_97c31af8_N0
type SR_LN008_97c31af8_N2 0xd0
  set 0xc 0x8000
type SR_LN008_97c31af8_N3 0x8
  ptr 0x4 SR_LN008_97c31af8_N5
type SR_LN008_97c31af8_N4 0x400
  ptr 0x0 SR_LN008_97c31af8_N5
  ptr 0x4 SR_LN008_97c31af8_N3
type SR_LN008_97c31af8_N5 0x400
  ptr 0x4 SR_LN008_97c31af8_N2
func LN008
  arg 0 ptr SR_LN008_97c31af8_N4
  arg 1 ptr SR_LN008_97c31af8_N1
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
  arg 7 pick 0x0
# CALLRET at 0x97c31aa8 returns 0x4000fef4 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c31b2c __ZNSt8_Rb_treeISbIcSt11char_traitsIcE14pool_allocatorIcEESt4pairIKS4_S4_ESt10_Select1stIS7_ESt4lessIS4_ES2_IS7_EE7_M_copyEPSt13_Rb_tree_nodeIS7_ESG_ returns *SR_LN008_97c31af8_N5: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
