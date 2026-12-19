# RenumberOperandIndices (stock 97bf1d8c), rz, normal-completion spec for operand kind 3 (fork F, Dec 18): this+0x20 -> cell -> list of 2 nodes (+8 next, +0xc top 3 bits = operand count 2, operands 8 bytes from +0x10, flag words at +0x1c / +0x14, halfword indices at +0x22 / +0x1a); node 1 matches the operand (flags 0x1000000 / 0x40000, index 7 = operand index 7) so the index is rewritten to 9; node 2 has mismatching flags/index. arg1 = operand (byte kind, halfword +0x12 = 7), arg2 = new index 9.
type FRRN2 0x40
  set 0xc 0x40000000
  set 0x14 0x40000
  set 0x1c 0x1000000
  u16 0x1a 5 5
  u16 0x22 5 5
type FRRN1 0x40
  set 0xc 0x40000000
  set 0x14 0x40000
  set 0x1c 0x1000000
  u16 0x1a 7 7
  u16 0x22 7 7
  ptr 0x8 FRRN2
type FRRCELL 0x10
  ptr 0x0 FRRN1
type FRROP 0x20
  set 0x0 0x3000000
  u16 0x12 7 7
type FRRTHIS 0x40
  ptr 0x20 FRRCELL
func _PPStreamRenumberOperandIndices
  arg 0 ptr FRRTHIS
  arg 1 ptr FRROP
  arg 2 pick 9
