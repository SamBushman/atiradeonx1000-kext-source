# std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux block 97c31728: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_std__vector_TIntermNode__pool_allocator__97c31728_N0 0x40
  set 0x0 0x80808080
  set 0x4 0xffffffff
func std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux
  arg 0 ptr SR_std__vector_TIntermNode__pool_allocator__97c31728_N0
# CALLRET at 0x97c31708 returns 0xf9eb0000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0xf9eb0000   (import callees: force these returns in an interposed (imp) run)
