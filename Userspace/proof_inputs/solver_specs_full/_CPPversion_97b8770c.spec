# _CPPversion block 97b8770c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__CPPversion_97b8770c_N0 0xf0
  fnq 0x4 0 0xa
type SR__CPPversion_97b8770c_N1 0x40
  ptr 0x20 SR__CPPversion_97b8770c_N0
  set 0x28 0x11000100
func _CPPversion
gset SRD_a7b7c0a4 0x4000b014
# CALLRET at 0x97b876dc returns 0xa (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0xa: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
