# fork G, Dec 28: RemoveAllTreeNodes(node): stock builds a visitor table on the stack and calls (**(*node + 8))(node, &visitors, ...). NOT natively run.
type VT8 0x100
  fnrec 0x8
type NODE 0x40
  ptr 0x0 VT8
func RemoveAllTreeNodes
  arg 0 ptr NODE
