# fork G, Dec 28 rev 3: RemoveAllTreeNodes(node) stock 0x97ba0680. Body builds a visitor table on the stack and calls (*node->vtbl[8])(node, &visitors, ...). rev 2 used `fnrec` (host callback, rejected by the wild-branch guard: st=31 in every stock trial, d_h8s); rev 3 uses fnq. NOT natively run.
type RTVT 0x100
  fnq 0x8 1 0 1
type RTNODE 0x40
  ptr 0x0 RTVT
func RemoveAllTreeNodes
  arg 0 ptr RTNODE
