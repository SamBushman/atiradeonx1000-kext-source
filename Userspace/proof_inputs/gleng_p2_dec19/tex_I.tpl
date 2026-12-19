# _glTexParameterI_Exec(ctx, target, pname, params) emulator template
type TOBJ 0x600
type PARM 0x40
  set 0x0 {P0}
  set 0x4 {P1}
  set 0x8 {P2}
  set 0xc {P3}
type CTX 0x9000
  set 0x4a10 {B}
  set 0x7574 {E}
  set 0x53d4 0
  ptr 0x5154 TOBJ
  ptr 0x5158 TOBJ
  ptr 0x515c TOBJ
  ptr 0x5160 TOBJ
  ptr 0x5164 TOBJ
func _glTexParameterI_Exec
  arg 0 ptr CTX
  arg 1 pick {T}
  arg 2 pick {N}
  arg 3 ptr PARM
