# TParseContext__samplerErrorCheck block 97b9bc14: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_TParseContext__samplerErrorCheck_97b9bc14_N0 0x40
  set 0x1 0xe00
  set 0x11 0x80
  set 0x15 0x80808000
func TParseContext__samplerErrorCheck
  arg 2 ptr SR_TParseContext__samplerErrorCheck_97b9bc14_N0
# CALLRET at 0x97b9bc04 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b9bde8 __ZN13TParseContext15containsSamplerER5TType returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
