# _ShGetCompilerShaderToProgramString block 97ba25a0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR62ab8ffb_N0 0x400
  ptr 0x0 SR62ab8ffb_N2
type SR62ab8ffb_N1 0x400
  ptr 0x0 SR62ab8ffb_N3
type SR62ab8ffb_N2 0x400
  fnq 0x2c 1 0x0
type SR62ab8ffb_N3 0x400
  fnq 0x8 0 0x4000012c
func _ShGetCompilerShaderToProgramString
  arg 0 ptr SR62ab8ffb_N1
# CALLRET at 0x97ba2584 returns 0x4000012c (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns *SR62ab8ffb_N0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
