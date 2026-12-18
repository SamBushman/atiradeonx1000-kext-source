# std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux block 97c31728: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa4fdb049_N0 0x400
  set 0x0 0x4040404
  set 0x4 0x1
  set 0x8 0x1
  set 0xc 0x1
func std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux
  arg 0 ptr SRa4fdb049_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c31708 returns 0xfeedddf6 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0xfeedddf6   (import callees: force these returns in an interposed (imp) run)
