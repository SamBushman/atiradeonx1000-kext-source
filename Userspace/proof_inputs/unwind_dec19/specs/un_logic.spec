# logic_error::logic_error(const string&) (stock 97c17b6c), forced landing at the call 97c17b9c (bl 97c23a00) into pad 97c17ba4 (fork F, Dec 19): arg0 = this (receives the vtable word and the string at this+4), arg1 = the source string (never read: the call is replaced by the landing). Pad: r29 = exception, ~logic_error base destructor on this (97c239e0), _Unwind_Resume (97c23700; FNFUZZ_ENDON=__Unwind_Resume ends the trial).
type UNTHIS 0x40
type UNSTR 0x10
func __ZNSt11logic_errorC4ERKSs
  arg 0 ptr UNTHIS
  arg 1 ptr UNSTR
