# TFunction__dump block 97ba2afc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TFunction__dump_97ba2afc_N0 0x100
  ptr 0x0 SR_TFunction__dump_97ba2afc_N1
  ptr 0x4 SR_TFunction__dump_97ba2afc_N3
  set 0xf4 0x100
type SR_TFunction__dump_97ba2afc_N1 0x20
type SR_TFunction__dump_97ba2afc_N2 0x400
  fnq 0x8 0 0x3ffffffc
type SR_TFunction__dump_97ba2afc_N3 0x400
type SR_TFunction__dump_97ba2afc_N4 0x40
  ptr 0x0 SR_TFunction__dump_97ba2afc_N2
  ptr 0x4 SR_TFunction__dump_97ba2afc_N0
func TFunction__dump
  arg 0 ptr SR_TFunction__dump_97ba2afc_N4
gset SRD_a7b7ba80 0x4000e00c
# CALLRET at 0x97ba2ac8 returns 0x3ffffffc (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x3ffffffc: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
