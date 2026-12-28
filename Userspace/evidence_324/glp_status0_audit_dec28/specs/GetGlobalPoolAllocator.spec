# fork G, Dec 28 (rev 2): GetGlobalPoolAllocator() returns *_gPollAllocThreadData. Stock-normal 0 in old runs because the global is NULL. Same mechanism as F's normal-completion specs (nc_pastr.spec): gset SRD_a7b7ba1c &NCTD. NOT natively run.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
func GetGlobalPoolAllocator
gset SRD_a7b7ba1c &NCTD
