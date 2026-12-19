# __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC4ERKS3_mm: valid-object-graph normal-completion case (fork F, Dec 18): basic_string(const basic_string& str, size_type pos=2, size_type n=3) with a valid COW rep (len 0x10, cap 0x20, refcount 0), data pointer at str+4
type NCPSBUF 0x60
  set 0x0 0x10
  set 0x4 0x20
  set 0x8 0x0
type NCPSOBJ 0x10
  ptr 0x4 NCPSBUF 100 +0xc
type NCPSOUT 0x10
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC4ERKS3_mm
  arg 0 ptr NCPSOUT
  arg 1 ptr NCPSOBJ
  arg 2 pick 0x2
  arg 3 pick 0x3
# The string's allocator is the global pool: `_gPollAllocThreadData` (stock a7b7ba1c) -> thread-data node -> TPoolAllocator (pageSize +4, alignmentMask +0xc, currentPageOffset +0x14, currentPage +0x1c) with room in the current page, so TPoolAllocator::allocate takes its fast path and returns memory inside the page node
type NCPAGE 0x800
type NCPOOL 0x40
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
gset SRD_a7b7ba1c &NCTD
