# AddressTempAllocator__getTemporary block 97bb9e50: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR8c4629d5_N0 0x400
  set 0x0 0x100000
  set 0x4 0x10000002
type SR8c4629d5_N1 0x400
func AddressTempAllocator__getTemporary
  arg 0 ptr SR8c4629d5_N1
# CALLRET at 0x97bb9da8 returns 0x4000005c (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:*SR8c4629d5_N0   (import callees: force these returns in an interposed (imp) run)
