type OPND 0x20
type ONE 0x10
  ptr 0x00 OPND
type HOLD 0x10
  parr 0x00 OPND 0x04 30 30
type THIS 0x100
func __ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandS2_i
  arg 0 ptr THIS
  arg 1 ptr ONE
  arg 5 ptr HOLD
  arg 2 rel 5 deref 0
  arg 3 int 30 30
