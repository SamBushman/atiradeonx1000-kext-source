# operator+(const string&, const string&) (stock 97c16848), forced landing at the call 97c1686c (bl 97c14880, append) into pad 97c16874 (fork F, Dec 19): r4 = lhs string (valid COW rep, refcount 0), r5 = rhs; the copy constructor 97c13738 runs natively (refcount increment), the pad destroys the copy (97c13a3c) then _Unwind_Resume (FNFUZZ_ENDON).
type UNREP 0x100 share
  set 0x0 0x5
  set 0x4 0x10
type UNSTR 0x10
  ptr 0x0 UNREP 100 +0xc
type UNSTR2 0x10
  ptr 0x0 UNREP 100 +0xc
type UNTHIS 0x40
func __ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_ERKS6_S8_
  arg 0 ptr UNTHIS
  arg 1 ptr UNSTR
  arg 2 ptr UNSTR2
