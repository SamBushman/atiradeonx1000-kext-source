# round 3: BT also has a (zero) bucket array at +0x18 and SRC+0 is a non-null pointer (its first byte 0x50 = "P"), so the rot partner BindingTable__FindClientUniformBindingLocationByName(this, str = the SRC pointer) reads the 1-char name "P", finds nothing in the empty +0x18 buckets and returns -1 instead of faulting (name probe pointer non-null). Insert copies the binding (next field overwritten).
# BindingTable::InsertClientAttribBinding (stock 97bb0b60) valid-input spec (fork F, Dec 19, h4P2): arg0 = table (+0 hash size 1, +0xc = sorted list of 0..3 Binding nodes {+0 next, +0x14 location}, +0x10 bucket array with 0 or 1 existing node), arg1 = a Binding to copy {+8 name, +0x14 location, +0x20 index}; second alternative: NULL arg1 -> early return 0.
type BNDK 0x38
  str 0x8 k
  set 0xc 107
  set 0x10 1
type BKT 0x10
  ptr 0x0 BNDK 50
type BNDL 0x38
  u32 0x14 0 5
  u32 0x20 0 5
type BKZ 0x10
type BT 0x60
  set 0x0 1
  ptr 0x18 BKZ
  list 0xc BNDL 0 3 0
  ptr 0x10 BKT
type SRC 0x38
  ptr 0x0 BNDK 100
  str 0x8 a|bc|def|k
  u32 0x14 0 5
  u32 0x20 0 5
func BindingTable__InsertClientAttribBinding
  arg 0 ptr BT
  arg 1 ptr SRC
func BindingTable__InsertClientAttribBinding
  arg 0 ptr BT
  arg 1 null
