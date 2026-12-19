# yy_delete_buffer: valid-object-graph normal-completion case (fork F, Dec 18): b is the CURRENT buffer (the global `_yy_current_buffer`, stock a7b7e83c, points at the same shared node as arg0) and an owned buffer (+0x14 = 1, +4 = char buffer node). The real run frees both through yy_flex_free -> libc free() of arena memory, which faults: yy_flex_free (stock 97baddd8) is forced to return 0 on both sides (FNFUZZ_STUBFN in the command), so the call and its argument are compared and the function returns normally.
type NCYYBUF 0x40 share
  ptr 0x4 NCYYCH
  set 0x14 0x1
type NCYYCH 0x40
func yy_delete_buffer
  arg 0 ptr NCYYBUF
gset SRD_a7b7e83c &NCYYBUF
