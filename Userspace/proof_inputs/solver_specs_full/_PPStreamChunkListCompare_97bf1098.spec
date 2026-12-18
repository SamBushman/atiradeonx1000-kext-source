# _PPStreamChunkListCompare block 97bf1098: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR73f7e67d_N0 0x400
  set 0x8 0x80808080
type SR73f7e67d_N1 0x400
  ptr 0x0 SR73f7e67d_N2
  set 0x8 0x80
type SR73f7e67d_N2 0x400
  set 0x8 0x80000102
type SR73f7e67d_N3 0x40
  ptr 0x0 SR73f7e67d_N0
  set 0x8 0x80
func _PPStreamChunkListCompare
  arg 0 ptr SR73f7e67d_N1
  arg 1 ptr SR73f7e67d_N3
# CALLRET at 0x97bf1078 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97bf0e10 _PPStreamChunkCompare returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
