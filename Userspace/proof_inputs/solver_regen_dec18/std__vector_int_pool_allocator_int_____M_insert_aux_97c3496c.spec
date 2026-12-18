# std__vector_int_pool_allocator_int_____M_insert_aux block 97c3496c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1cae8e4b_N0 0x400
  set 0x0 0x4040404
  set 0x4 0x4100
  set 0x8 0x4102
  set 0xc 0x4102
func std__vector_int_pool_allocator_int_____M_insert_aux
  arg 0 ptr SR1cae8e4b_N0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c3494c returns 0xfffffd06 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0xfffffd06   (import callees: force these returns in an interposed (imp) run)
