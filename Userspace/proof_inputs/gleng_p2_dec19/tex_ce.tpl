# _glTexParameteriv_CompExec / fv_CompExec (ctx, target, pname, params) emulator template: list ctx (shape of the DPCTX in gleng_graph_spec.txt) + texture bindings
type TOBJ 0x600
type PARM 0x40
  set 0x0 {P0}
  set 0x4 {P1}
  set 0x8 {P2}
  set 0xc {P3}
type DPT 0x1000
type DPH 0x8000
  u32 0x10 0 0
  ptr 0x14 DPT
  set 0x18 0x400
type CTX 0x7700
  ptr 0x53e8 DPH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a10 {B}
  set 0x7574 {E}
  set 0x53d4 0
  ptr 0x5154 TOBJ
  ptr 0x5158 TOBJ
  ptr 0x515c TOBJ
  ptr 0x5160 TOBJ
  ptr 0x5164 TOBJ
func _glTexParameteriv_CompExec
  arg 0 ptr CTX
  arg 1 pick {T}
  arg 2 pick {N}
  arg 3 ptr PARM
