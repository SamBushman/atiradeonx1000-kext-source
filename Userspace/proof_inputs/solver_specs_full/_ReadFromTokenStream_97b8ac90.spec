# _ReadFromTokenStream block 97b8ac90: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _ReadFromTokenStream
gset SRD_a7b7c0a4 0x4000b014
# CALLRET at 0x97b8ac30 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40000000   (import callees: force these returns in an interposed (imp) run)
