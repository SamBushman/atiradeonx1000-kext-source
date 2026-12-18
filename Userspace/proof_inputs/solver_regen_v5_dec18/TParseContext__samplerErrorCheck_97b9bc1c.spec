# TParseContext__samplerErrorCheck block 97b9bc1c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRde3d7abf_N0 0x400
  set 0x0 0xe
  set 0x14 0x80808080
func TParseContext__samplerErrorCheck
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 ptr SRde3d7abf_N0
  arg 3 pick 0x0
# CALLRET at 0x97b9bc04 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b9bde8 __ZN13TParseContext15containsSamplerER5TType returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c3226c __ZN5TType14getBasicStringE10TBasicType returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
