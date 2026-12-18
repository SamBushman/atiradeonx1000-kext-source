# AddressTempAllocator__getTemporary block 97bb9e34: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdd714a4a_N0 0x1c
  set 0x0 0x402000
type SRdd714a4a_N1 0x400
func AddressTempAllocator__getTemporary
  arg 0 ptr SRdd714a4a_N1
# CALLRET at 0x97bb9da8 returns 0x4000ff60 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:*SRdd714a4a_N0   (import callees: force these returns in an interposed (imp) run)
