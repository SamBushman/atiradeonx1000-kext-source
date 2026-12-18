# _LookUpLocalSymbol block 97b8a2a0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__LookUpLocalSymbol_97b8a2a0_N0 0x8
type SR__LookUpLocalSymbol_97b8a2a0_N1 0x40
  ptr 0x14 SR__LookUpLocalSymbol_97b8a2a0_N0
func _LookUpLocalSymbol
  arg 0 ptr SR__LookUpLocalSymbol_97b8a2a0_N1
gset SRD_a7b7c0ac 0x4000b004
# CALLRET at 0x97b8a258 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b8a284 returns 0x80000001 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=GetReversedAtom:1:0x0,GetReversedAtom:2:0x80000001   (import callees: force these returns in an interposed (imp) run)
