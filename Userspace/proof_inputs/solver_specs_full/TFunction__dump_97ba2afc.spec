# TFunction__dump block 97ba2afc: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TFunction__dump_97ba2afc_N0 0x14
  set 0x8 0xe3
type SR_TFunction__dump_97ba2afc_N1 0xe0
  set 0x24 0x92929292
type SR_TFunction__dump_97ba2afc_N2 0x400
  ptr 0x0 SR_TFunction__dump_97ba2afc_N0
  ptr 0x4 SR_TFunction__dump_97ba2afc_N3
  set 0x40 0x92929292
  set 0x300 0x4000
type SR_TFunction__dump_97ba2afc_N3 0x40
  ptr 0x4 SR_TFunction__dump_97ba2afc_N1
func TFunction__dump
  arg 0 ptr SR_TFunction__dump_97ba2afc_N2
gset SRD_a7b7ba80 0x4000e00c
# CALLRET at 0x97ba2ac8 returns 0x4000ffe2 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4000ffe2: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
