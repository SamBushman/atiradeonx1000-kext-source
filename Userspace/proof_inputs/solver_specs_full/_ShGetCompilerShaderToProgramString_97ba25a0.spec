# _ShGetCompilerShaderToProgramString block 97ba25a0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__ShGetCompilerShaderToProgramString_97ba25a0_N0 0x40
  set 0x0 0x3ffffff8
  set 0x2c 0x3f3f3f3f
func _ShGetCompilerShaderToProgramString
  arg 0 ptr SR__ShGetCompilerShaderToProgramString_97ba25a0_N0
# CALLRET at 0x97ba2584 returns 0x4000e432 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x4000e432: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
