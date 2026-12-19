# operator+(const char*, const string&) (stock 97c16708), forced landing at a call in the try range 97c16748..90 into pad 97c16794 (fork F, Dec 19): r4 = the C string (strlen is an interposed import returning 0 in an imp row), r5 = rhs string (valid rep, length 5); calls before the landing site run natively with the pool allocator graph.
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
type UNCS 0x40
type UNMAL 0x400
func __ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_EPKS3_RKS6_
  arg 0 ptr UNTHIS
  arg 1 str "ab"
  arg 2 ptr UNSTR
gset SRD_a7b7ba1c &NCTD
