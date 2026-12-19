# std__allocator_wchar_t___allocate (stock 97c177e0) mech3 valid-graph spec alloc_toobig (fork F, Dec 19, gen_m3b.py): n >= 0x40000000: std::__throw_bad_alloc (native) -> ___cxa_throw terminal event (97c17814/20 arms)
type M3A 0x10
type M3EXC 0x100
func std__allocator_wchar_t___allocate
  arg 0 ptr M3A
  arg 1 pick 0x40000000
