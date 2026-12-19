# std::string::_M_replace<const char*>(iterator, iterator, const char*, const char*) (stock 97c16c44), forced landing at 97c16c70 (bl 97c16930, first try range, pad 97c16c78) or 97c16cac (bl 97c16cf4, pad 97c16cb4) (fork F, Dec 19): [r6, r7) = an empty range of one buffer, the allocator = the global pool (NCTD), so the _S_construct at 97c16c70 yields the empty rep without allocation; this (r3) is a default-initialised string object whose word 0 points to a valid rep.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type UNREP 0x100 share
  set 0x0 0x5
  set 0x4 0x10
type UNSTR 0x10
  ptr 0x0 UNREP 100 +0xc
type UNSTR2 0x10
  ptr 0x0 UNREP 100 +0xc
type UNTHIS 0x40
type UNBUF 0x40 share
type UNMAL 0x400
func __ZNSs10_M_replaceIPKcEERSsN9__gnu_cxx17__normal_iteratorIPcSsEES6_T_S7_St18input_iterator_tag
  arg 0 ptr UNSTR
  arg 1 pick 0
  arg 2 pick 0
  arg 3 ptr UNBUF
  arg 4 rel 3 val 0
gset SRD_a7b7ba1c &NCTD
