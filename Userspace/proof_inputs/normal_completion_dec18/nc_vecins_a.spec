# std__vector_TIntermNode__pool_allocator_TIntermNode_____insert: valid-object-graph normal-completion case A (fork F, Dec 18): vector with spare capacity (finish != end_of_storage) and pos == finish, so the element is constructed in place (blocks 97c31818/20/30); array node is shared so pos is an interior pointer of the vector's own storage
type NCVARR 0x80 share
type NCVELT 0x10
type NCVVEC 0x20
  ptr 0x4 NCVARR
  padd 0x8 0x4 0x8
  padd 0xc 0x4 0x40
type NCVOUT 0x10
func std__vector_TIntermNode__pool_allocator_TIntermNode_____insert
  arg 0 ptr NCVOUT
  arg 1 ptr NCVVEC
  arg 2 ptr NCVARR 100 +8
  arg 3 ptr NCVELT
