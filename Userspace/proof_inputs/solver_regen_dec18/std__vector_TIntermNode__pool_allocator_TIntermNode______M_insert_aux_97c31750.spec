# std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux block 97c31750: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe567aebc_N0 0x400
  set 0x0 0x80808080
func std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux
  arg 0 ptr SRe567aebc_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c31708 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0x0   (import callees: force these returns in an interposed (imp) run)
