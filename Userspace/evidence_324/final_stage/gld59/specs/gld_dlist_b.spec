# gld_dlist_b.spec (fork G, Dec 18): DListNode__clear on a list of TWO embedded nodes (list+0x20, list+0x30): list+8 -> node1, node1+8 -> node2, node2+8 -> list+0xc; each node word 0 = vtable whose word 4 is a no-op callback (fnq callback 0).
type Vt 0x10
  fnq 0x04 0 0
type Lst 0x60
  self 0x08 0x20
  rand 0x10
  ptr 0x20 Vt
  self 0x28 0x30
  ptr 0x30 Vt
  self 0x38 0xc
func DListNode__clear
  arg 0 ptr Lst
func DList__initSentinel
  arg 0 ptr Lst
