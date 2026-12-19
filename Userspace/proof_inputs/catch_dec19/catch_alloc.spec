# catch-frame row for std::__default_alloc_template<true,0>::allocate (stock 97c17424), cleanup pad 97c17508 (Lock dtor + _Unwind_Resume) (fork F, Dec 19, for fork G)
# State the real throw needs: n <= 0x80 so the pool path runs (force_new <= 0: _getenv returns 0 -> force_new = -1); empty free-list slots 0..15; start_free = end_free = heap_size = 0.
# allocate -> _S_refill (97c17868) -> _S_chunk_alloc (97c178f4): bytes_left = 0 < size, no remnant to put on a free list, bytes_to_get = 2*size*20 + round_up(heap_size>>4) -> bl __Znwm (97c179e4). FNFUZZ_THROWAT=__Znwm:1 (or _malloc:1 if head reaches it) throws from there; unwinding passes refill/chunk_alloc and lands in allocate pad 97c17508.
# gset zeroes the pool words before each call (data file: SRD_FL<i> = _S_free_list[i], SRD_START/END/HEAP, SRD_FNEW = _S_force_new).
func __ZNSt24__default_alloc_templateILb1ELi0EE8allocateEm
  arg 0 pick 8 16 24 32 48 64 96 128
gset SRD_FL0 0
gset SRD_FL1 0
gset SRD_FL2 0
gset SRD_FL3 0
gset SRD_FL4 0
gset SRD_FL5 0
gset SRD_FL6 0
gset SRD_FL7 0
gset SRD_FL8 0
gset SRD_FL9 0
gset SRD_FL10 0
gset SRD_FL11 0
gset SRD_FL12 0
gset SRD_FL13 0
gset SRD_FL14 0
gset SRD_FL15 0
gset SRD_START 0
gset SRD_END 0
gset SRD_HEAP 0
