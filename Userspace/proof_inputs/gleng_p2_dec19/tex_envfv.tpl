# _glTexEnvfv_Exec(ctx, target, pname, float *params) emulator template
type PARM 0x40
  set 0x0 {P0}
  set 0x4 {P1}
  set 0x8 {P2}
  set 0xc {P3}
type TOBJ 0x600
type PBLK 0x100
  set 0x20 0x40
type CTX 0x9000
  set 0x5434 {F}
  ptr 0x5430 PBLK
  set 0x4a10 {B}
  set 0x7574 {E}
  set 0x53d4 0
  ptr 0x468c TOBJ
func _glTexEnvfv_Exec
  arg 0 ptr CTX
  arg 1 pick {T}
  arg 2 pick {N}
  arg 3 ptr PARM
