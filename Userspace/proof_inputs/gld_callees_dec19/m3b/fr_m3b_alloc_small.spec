# std__allocator_wchar_t___allocate (stock 97c177e0) mech3 valid-graph spec alloc_small (fork F, Dec 19, gen_m3b.py): n = 8: __default_alloc_template<true,0>::allocate(32) runs natively with malloc (the 32-byte small-object free list refill) forced to a node (97c1781c arm)
type M3A 0x10
type M3BLK 0x2000
func std__allocator_wchar_t___allocate
  arg 0 ptr M3A
  arg 1 pick 8
