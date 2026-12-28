# fork G, Dec 28: SetGlobalPoolAllocatorPtr(p): *_gPollAllocThreadData = p; return p. Needs the global to point at a writable cell. NOT natively run.
type POOLX 0x40
  randfill 0 0x40 0x40000000
type CELL 0x8
  ptr 0x0 POOLX
  set 0x4 0
func SetGlobalPoolAllocatorPtr
  gptr _gPollAllocThreadData CELL
  arg 0 ptr POOLX
