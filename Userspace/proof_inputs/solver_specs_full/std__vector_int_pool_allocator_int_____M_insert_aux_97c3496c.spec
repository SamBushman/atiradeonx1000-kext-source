# std__vector_int_pool_allocator_int_____M_insert_aux block 97c3496c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_std__vector_int_pool_allocator_int_____M_97c3496c_N0 0x40
  set 0x3 0x8800000
  set 0x7 0x800000
  set 0xb 0x2800000
  set 0xf 0x2000000
func std__vector_int_pool_allocator_int_____M_insert_aux
  arg 0 ptr SR_std__vector_int_pool_allocator_int_____M_97c3496c_N0
# CALLRET at 0x97c3494c returns 0x7b7bb77f (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0x7b7bb77f   (import callees: force these returns in an interposed (imp) run)
