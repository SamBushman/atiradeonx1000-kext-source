# gld_dlist_a.spec (fork G, Dec 18): DListNode__clear / DList__initSentinel on an EMPTY intrusive list: list+8 = list+0xc (sentinel), list+0x10 = random.
type Lst 0x60
  self 0x08 0xc
  rand 0x10
func DListNode__clear
  arg 0 ptr Lst
func DList__initSentinel
  arg 0 ptr Lst
