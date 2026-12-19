# VARIANT b (fork F): non-empty range (end = beg+5) -> the _S_create / copy path 97c3310c,97c3311c,97c33134; same pool graph as a. # std::basic_string<char, pool_allocator>::_S_construct(InIter beg, InIter end, const allocator& a) (stock 97c330a8), rz, normal-completion spec (fork F, Dec 18): beg == end (shared node) and the allocator's pool pointer equals the global pool (_gPollAllocThreadData -> pool), so the empty-rep branch (97c330e8 .. 97c33144) is taken: the shared empty rep's refcount is incremented atomically and its data pointer returned.
type FRSCB 0x40 share
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type FRSCAL 0x10
  ptr 0x0 NCPOOL
type NCTD 0x10
  ptr 0x0 NCPOOL
func __ZNSbIcSt11char_traitsIcE14pool_allocatorIcEE12_S_constructIN9__gnu_cxx17__normal_iteratorIPcS3_EEEES7_T_S9_RKS2_St20forward_iterator_tag
  arg 0 ptr FRSCB
  arg 1 rel 0 val 5
  arg 2 ptr FRSCAL
gset SRD_a7b7ba1c &NCTD
