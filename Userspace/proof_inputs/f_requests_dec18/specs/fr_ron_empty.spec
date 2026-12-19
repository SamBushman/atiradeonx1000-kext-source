# RenumberOperandIndices: empty list (cell -> NULL): early return at 97bf1d98
type FRRCELL 0x10
type FRRTHIS 0x40
  ptr 0x20 FRRCELL
type FRROP 0x20
func _PPStreamRenumberOperandIndices
  arg 0 ptr FRRTHIS
  arg 1 ptr FRROP
  arg 2 pick 9
