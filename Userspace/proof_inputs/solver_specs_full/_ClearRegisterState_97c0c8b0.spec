# _ClearRegisterState block 97c0c8b0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _ClearRegisterState
# CALLRET at 0x97c0c898 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=HashSetIteratorNext:1:0x1   (import callees: force these returns in an interposed (imp) run)
