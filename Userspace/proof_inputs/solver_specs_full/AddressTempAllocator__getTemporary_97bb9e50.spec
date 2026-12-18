# AddressTempAllocator__getTemporary block 97bb9e50: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_AddressTempAllocator__getTemporary_97bb9e50_N0 0x400
type SR_AddressTempAllocator__getTemporary_97bb9e50_N1 0x40
func AddressTempAllocator__getTemporary
  arg 0 ptr SR_AddressTempAllocator__getTemporary_97bb9e50_N1
# CALLRET at 0x97bb9da8 returns 0x4000bffc (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:0x4000bffc   (import callees: force these returns in an interposed (imp) run)
