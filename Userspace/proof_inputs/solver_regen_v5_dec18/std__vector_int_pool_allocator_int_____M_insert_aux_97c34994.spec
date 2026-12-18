# std__vector_int_pool_allocator_int_____M_insert_aux block 97c34994: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR6e3956d3_N0 0x400
  set 0x0 0x80808080
  set 0x4 0x102
  set 0x8 0x103
  set 0xc 0x103
func std__vector_int_pool_allocator_int_____M_insert_aux
  arg 0 ptr SR6e3956d3_N0
  arg 1 pick 0x102
  arg 2 pick 0x0
  arg 3 pick 0x0
# CALLRET at 0x97c3494c returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97ba0294 __ZN14TPoolAllocator8allocateEm returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
