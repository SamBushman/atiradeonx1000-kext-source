# ava_clear_list_marker (stock VA 0x8800, 28 B): (ctx) writes 0 at *(ctx+0x15164)-0xc. Needs ctx+0x15164 = a valid pointer at least 0xc into a node. Fork F Dec 20.
type CL_LIST 0x40
type CL_CTX 0x15200
  ptr 0x15164 CL_LIST 100 +0x10
func ava_clear_list_marker
  arg 0 ptr CL_CTX
