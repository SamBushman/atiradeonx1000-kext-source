# AddressTempAllocator__getTemporary block 97bb9e44: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AddressTempAllocator__getTemporary_97bb9e44_N0 0x40
func AddressTempAllocator__getTemporary
  arg 0 ptr SR_AddressTempAllocator__getTemporary_97bb9e44_N0
# CALLRET at 0x97bb9da8 returns 0x40008101 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x40008101   (import callees: force these returns in an interposed (imp) run)
