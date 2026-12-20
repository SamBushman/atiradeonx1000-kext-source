# BindingTable::GetAttribBindingByIndex (stock 97bb1098), GetAttribBindingNameByLocation, FindUniformBindingByIndex valid-input spec (fork F, Dec 19, h4P2 round 2): arg0 = table {+0xc attribute binding list, +0x14 uniform binding list}; Binding node {+0 next, +8 name, +0x14 location, +0x20 active index}. Attribute list: locations 0/4/8, indexes 0/1/2; uniform list: locations 2/6, indexes 0/1 (different values so the sibling rows differ). Each row has one func block; the three rows share these types so any of them can be the rot partner of another (same table, same arg shape (this, long)).
type ATT2 0x38
  str 0x8 att2
  set 0x14 8
  set 0x20 2
type ATT1 0x38
  str 0x8 att1
  set 0x14 4
  set 0x20 1
  ptr 0x0 ATT2 90
type ATT0 0x38
  str 0x8 att0
  set 0x14 0
  set 0x20 0
  ptr 0x0 ATT1 90
type UNI1 0x38
  str 0x8 uni1
  set 0x14 6
  set 0x20 1
type UNI0 0x38
  str 0x8 uni0
  set 0x14 2
  set 0x20 0
  ptr 0x0 UNI1 90
type BTI 0x60
  ptr 0xc ATT0 90
  ptr 0x14 UNI0 90
func BindingTable__GetAttribBindingByIndex
  arg 0 ptr BTI
  arg 1 pick 0 1 2 3 7 1
func BindingTable__GetAttribBindingNameByLocation
  arg 0 ptr BTI
  arg 1 pick 0 4 8 2 12 4
func BindingTable__FindUniformBindingByIndex
  arg 0 ptr BTI
  arg 1 pick 0 1 2 5 1
