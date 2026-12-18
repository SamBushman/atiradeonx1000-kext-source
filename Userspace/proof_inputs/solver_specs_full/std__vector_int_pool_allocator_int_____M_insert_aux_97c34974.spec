# std__vector_int_pool_allocator_int_____M_insert_aux block 97c34974: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_std__vector_int_pool_allocator_int_____M_97c34974_N0 0x40
  set 0x2 0x4047780
  set 0x6 0x9a7780
  set 0xa 0x9a7780
  set 0xe 0x9a0000
func std__vector_int_pool_allocator_int_____M_insert_aux
  arg 0 ptr SR_std__vector_int_pool_allocator_int_____M_97c34974_N0
  arg 1 pick 0x7780009a
# CALLRET at 0x97c3494c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=_ZN14TPoolAllocator8allocateEm:1:0x0   (import callees: force these returns in an interposed (imp) run)
