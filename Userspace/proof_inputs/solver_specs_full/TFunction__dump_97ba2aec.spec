# TFunction__dump block 97ba2aec: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TFunction__dump_97ba2aec_N0 0x400
  set 0x0 0x40000422
  set 0x8 0xc2c2c2c2
type SR_TFunction__dump_97ba2aec_N1 0x40
  ptr 0x0 SR_TFunction__dump_97ba2aec_N0
  set 0x4 0x3ffffffc
func TFunction__dump
  arg 0 ptr SR_TFunction__dump_97ba2aec_N1
gset SRD_a7b7ba80 0x4000e00c
# CALLRET at 0x97ba2ac8 returns 0x40002622 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x40002622: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
