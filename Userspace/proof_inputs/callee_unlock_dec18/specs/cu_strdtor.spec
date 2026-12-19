# std::string::~string (D4 body, stock 97c13a3c), imp row (fork F, Dec 18): the string owns its rep (refcount 0, len 0, cap 8), so the destroy path runs: _M_destroy -> operator delete -> free(rep). In an imp row `free` is INTERPOSED: the call is recorded (argument = the rep node address, normalised across images) and nothing is really freed, so the destroy path completes on both sides and the free argument is compared. (A ctx/rz row would call libc free() on arena memory, which faults.)
type CUSDREP 0x40
  set 0x4 0x8
type CUSDOBJ 0x10
  ptr 0x0 CUSDREP 100 +0xc
func __ZNSsD4Ev
  arg 0 ptr CUSDOBJ
