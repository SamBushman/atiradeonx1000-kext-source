# std::string::string(const string&, size_t pos, size_t n) (stock 97c13810), forced landing at the call 97c13860 (bl 97c16f8c) into pad 97c13888 (fork F, Dec 19): r4 = source string object (word 0 = data pointer into a COW rep: rep+0 length 5, +4 capacity 0x10, +8 refcount 0, data at +0xc), pos = 1, n = 2; the two callees before the site (97c132c4, 97c13334) run natively.
type UNREP 0x100
  set 0x0 0x5
  set 0x4 0x10
type UNSTR 0x10
  ptr 0x0 UNREP 100 +0xc
type UNTHIS 0x40
func __ZNSsC4ERKSsmm
  arg 0 ptr UNTHIS
  arg 1 ptr UNSTR
  arg 2 pick 1
  arg 3 pick 2
