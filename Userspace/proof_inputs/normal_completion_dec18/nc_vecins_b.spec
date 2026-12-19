# std__vector_TIntermNode__pool_allocator_TIntermNode_____insert: valid-object-graph normal-completion case B (fork F, Dec 18): the vector is FULL (finish == end_of_storage) so insert calls _M_insert_aux (blocks 97c3183c, 97c31844), which allocates a bigger array through the vector's own pool_allocator (the vector's first word = a TPoolAllocator* with room in its current page: allocate takes its fast path)
type NCVARR 0x80 share
type NCVELT 0x10
type NCPAGE 0x800
type NCPOOL 0x40
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCVVEC 0x20
  ptr 0x0 NCPOOL
  ptr 0x4 NCVARR
  padd 0x8 0x4 0x8
  padd 0xc 0x4 0x8
type NCVOUT 0x10
func std__vector_TIntermNode__pool_allocator_TIntermNode_____insert
  arg 0 ptr NCVOUT
  arg 1 ptr NCVVEC
  arg 2 ptr NCVARR 100 +8
  arg 3 ptr NCVELT
