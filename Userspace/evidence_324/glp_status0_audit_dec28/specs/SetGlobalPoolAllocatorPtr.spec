# fork G, Dec 28 (rev 2): SetGlobalPoolAllocatorPtr(p): *_gPollAllocThreadData = p; return p. Global must point at a writable cell (NCTD). NOT natively run.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
func SetGlobalPoolAllocatorPtr
  arg 0 ptr NCPOOL
gset SRD_a7b7ba1c &NCTD
