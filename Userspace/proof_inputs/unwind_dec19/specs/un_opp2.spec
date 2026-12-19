# operator+(char, const string&) (stock 97c167c4), forced landing at a call in the try range 97c167f4..14 into pad 97c16818 (fork F, Dec 19): this = result (default-constructed by 97c1368c to the empty rep), r5 = rhs string (valid rep, length 5); the reserve 97c145e8 (site 97c167f4) and push_back 97c14a80 (97c16804) run natively with the pool allocator graph when the landing site is later.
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
type UNMAL 0x400
func __ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_ES3_RKS6_
  arg 0 ptr UNTHIS
  arg 1 pick 0x41
  arg 2 ptr UNSTR
gset SRD_a7b7ba1c &NCTD
