# std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux block 97c31730: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_std__vector_TIntermNode__pool_allocator__97c31730_N0 0x40
  set 0x1 0x80808000
  set 0x5 0x3e00
  set 0x9 0x3e00
  set 0xd 0x3e00
func std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux
  arg 0 ptr SR_std__vector_TIntermNode__pool_allocator__97c31730_N0
  arg 1 pick 0x3e
# CALLRET at 0x97c31708 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0x0   (import callees: force these returns in an interposed (imp) run)
