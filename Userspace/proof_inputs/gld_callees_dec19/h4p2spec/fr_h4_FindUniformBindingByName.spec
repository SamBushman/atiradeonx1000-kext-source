# BindingTable::FindUniformBindingByName (stock 97bb17a8) valid-input spec (fork F, Dec 19, h4P2): arg0 = table with a 1-bucket hash (+0 = 1, +0x18 = bucket array), bucket 0 = chain of two Binding nodes {+4 next, +8 name, +0xc = sum of the name's chars, +0x10 = strlen}; arg1 = a name that matches the first node, the second, or neither (second func alternative: NULL name -> early arm).
type BNDB 0x38
  str 0x8 bc
  set 0xc 197
  set 0x10 2
type BNDA 0x38
  str 0x8 a
  set 0xc 97
  set 0x10 1
  ptr 0x4 BNDB 60
type BKT 0x10
  ptr 0x0 BNDA 85
type BT 0x60
  set 0x0 1
  ptr 0x18 BKT
func BindingTable__FindUniformBindingByName
  arg 0 ptr BT
  arg 1 str a|bc|zz|a|bc
func BindingTable__FindUniformBindingByName
  arg 0 ptr BT
  arg 1 null
