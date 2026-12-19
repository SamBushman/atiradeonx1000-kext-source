# gld_dlist_a2.spec (fork G, Dec 18): empty-list variant of DListNode__clear with a DISCRIMINATING rot partner: row IRInst__getOperandRecord (heads swapped) returns inst+0x8c+idx*0x18, not the list.
type Lst 0x60
  self 0x08 0xc
  rand 0x10
func DListNode__clear
  arg 0 ptr Lst
  arg 1 int 0 4
func IRInst__getOperandRecord
  arg 0 ptr Lst
  arg 1 int 0 4
