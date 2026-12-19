# _Rep::_M_destroy(const allocator&) (stock 97c165cc), forced landing at the call 97c16634 (mutex lock stub 97c1f260) or 97c16648 (97c1f200) into pad 97c16650 (fork F, Dec 19): rep+4 (capacity) = 0x10 so cap+0xd <= 0x80 and the not-multithreaded flag test selects the locked-pool path; SEL 1 -> _Unwind_Resume, SEL -1 -> __cxa_call_unexpected (FNFUZZ_ENDON both).
type UNREP 0x100
  set 0x4 0x100
type UNALLOC 0x10
func __ZNSs4_Rep10_M_destroyERKSaIcE
  arg 0 ptr UNREP
  arg 1 ptr UNALLOC
