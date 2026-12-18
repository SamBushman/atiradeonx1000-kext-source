# AddressTempAllocator__getTemporary block 97bb9e2c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR3165bf5c_N0 0x1c
  set 0x0 0x402000
type SR3165bf5c_N1 0x400
func AddressTempAllocator__getTemporary
  arg 0 ptr SR3165bf5c_N1
# CALLRET at 0x97bb9da8 returns 0x4000ff60 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:*SR3165bf5c_N0   (import callees: force these returns in an interposed (imp) run)
