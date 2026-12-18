# _LookUpLocalSymbol block 97b8a298: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _LookUpLocalSymbol
  arg 0 pick 0x3ffffffe
gset SRD_a7b7c0ac 0x4000b004
# CALLRET at 0x97b8a258 returns 0x84000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b8a284 returns 0x80010004,0x4000001 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=GetReversedAtom:1:0x84000000,GetReversedAtom:2:0x80010004,GetReversedAtom:3:0x4000001   (import callees: force these returns in an interposed (imp) run)
