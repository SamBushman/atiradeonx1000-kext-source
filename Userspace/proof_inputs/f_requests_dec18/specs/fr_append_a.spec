# pool_allocator std::string::append(const string&) (stock 97c33034), rz, normal-completion spec (fork F, Dec 18): this string data (this+4) -> rep {len 4, cap 4, refcount 1}; the argument has len 4, so 4+4 > cap and the function calls reserve (97c3306c / 97c33070, through the global pool allocator _gPollAllocThreadData with room in its current page) and then replaces.
type FRAREP1 0x40
  set 0x0 0x4
  set 0x4 0x4
  set 0x8 0x1
  istr 0xc abcd
type FRAREP2 0x40
  set 0x0 0x4
  set 0x4 0x4
  set 0x8 0x0
  istr 0xc wxyz
type FRATHIS 0x10
  ptr 0x0 NCPOOL
  ptr 0x4 FRAREP1 100 +0xc
type FRAARG 0x10
  ptr 0x4 FRAREP2 100 +0xc
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE6appendERKS3_
  arg 0 ptr FRATHIS
  arg 1 ptr FRAARG
gset SRD_a7b7ba1c &NCTD
