# std::string::string(const char* beg, const char* end, const allocator&) [C1 thunk 97c16930 -> C4 body] (fork F, Dec 18): arg0 = the result slot (4 bytes), beg/end are the same shared character buffer (end = beg + 5), arg3 = an allocator object (empty, 4 bytes). The real run allocates the rep with malloc
type CUSCBUF 0x40 share
type CUSCOUT 0x10
type CUSCALLOC 0x10
func __ZNSsC1IPKcEET_S2_RKSaIcE
  arg 0 ptr CUSCOUT
  arg 1 ptr CUSCBUF
  arg 2 ptr CUSCBUF 100 +5
  arg 3 ptr CUSCALLOC
