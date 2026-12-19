# __ZNSs5eraseEN9__gnu_cxx17__normal_iteratorIPcSsEES2_: valid-object-graph normal-completion case (fork F, Dec 18): a COW std::string (refcount 0, len 0x10, cap 0x20) whose data pointer is rep+0xc; the iterator(s) are interior pointers into the SAME shared rep (type STRBUF is `share`), so pos = iterator - begin() is valid and the erase completes (stock st=0 expected, not a fault)
type NCSTRBUF 0x60 share
  set 0x0 0x10
  set 0x4 0x20
  set 0x8 0x0
type NCSTROBJ 0x10
  ptr 0 NCSTRBUF 100 +0xc
type NCOUT 0x10
func __ZNSs5eraseEN9__gnu_cxx17__normal_iteratorIPcSsEES2_
  arg 0 ptr NCOUT
  arg 1 ptr NCSTROBJ
  arg 2 ptr NCSTRBUF 100 +0x10
  arg 3 ptr NCSTRBUF 100 +0x14
