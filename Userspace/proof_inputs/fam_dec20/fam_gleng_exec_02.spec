# FAMILY spec: GLEngine *_Exec / *_ListExec (621 open rows), fork F Dec 20 (gen_exec.py). ctx = GL context: +0x4a10 short (alt A: >= 0x8000 so `-1 < (short)` fails -> state OK path; alt B: 0..0x7fff), +0x7574 error latch, +0x53e8 list header, +0x4de0/+0x4df8 hook, objfill block at +0x5000. Args typed from decompiled parameter names (pointer-like -> CX_DATA). RUN WITHOUT FNFUZZ_LISTCTX. NOT emulator-verified.
type CX_DATA 0x100
  randfill 0 0x100 0x40000000
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000

type EX_CTXAa 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXAb 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 0
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type EX_CTXBba 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXBb 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 0
  u16 0x4a10 0 0x7fff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x501
  objfill 0x5000 0x400
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetString_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetString_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnvfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnvfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexGenfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexGenfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
func _glGetTexGeniv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexGeniv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetTexParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetTexParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetTexParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetTexParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetUniformLocationARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformLocationARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetUniformivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetUniformivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetVertexAttribPointervARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetVertexAttribPointervARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glHint_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glHint_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glHint_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glHint_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glHistogram_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glHistogram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glIndexPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glIndexd_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexd_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glInterleavedArrays_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glInterleavedArrays_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glIsBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsFenceAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsFenceAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsFramebufferEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsFramebufferEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsList_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glIsList_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glIsProgramARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glIsProgramARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glIsProgram_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glIsProgram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glIsQuery_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsQuery_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsRenderbufferEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsRenderbufferEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsShader_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsShader_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsTexture_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsTexture_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsVertexArrayEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIsVertexArrayEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLightModelf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightModelf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightModelfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLightModelfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLightModeli_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightModeli_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightModeliv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightModeliv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glLightf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glLightf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glLightfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glLightfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glLighti_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glLighti_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glLightiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glLightiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glLineStipple_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glLineStipple_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glLineWidth_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLineWidth_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLineWidth_ListExec
  arg 0 ptr EX_CTXAa
func _glLineWidth_ListExec
  arg 0 ptr EX_CTXBa
func _glLinkProgramARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLinkProgramARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLoadIdentity_Exec
  arg 0 ptr EX_CTXAa
func _glLoadIdentity_Exec
  arg 0 ptr EX_CTXBa
func _glLoadIdentity_ListExec
  arg 0 ptr EX_CTXAa
func _glLoadIdentity_ListExec
  arg 0 ptr EX_CTXBa
func _glLoadMatrixd_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glLoadMatrixd_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glLoadMatrixf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glLoadMatrixf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixd_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixd_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixf_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glLoadTransposeMatrixf_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glLockArraysEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glLockArraysEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glLogicOp_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLogicOp_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glMap1Color_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Color_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Index_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Index_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Normal_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Normal_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Texture1_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Texture1_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Texture2_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Texture2_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Texture3_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Texture3_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Vertex3_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Vertex3_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1Vertex4_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap1Vertex4_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap1d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr CX_DATA
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
func _glMap1d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr CX_DATA
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
func _glMap1f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glMap1f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glMap2Index_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2Index_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2Normal_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2Normal_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2Texture1_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2Texture1_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2Texture3_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2Texture3_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib1ARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib1ARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib2ARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib2ARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib3ARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMap2VertexAttrib3ARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMap2d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 ptr CX_DATA
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
func _glMap2d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 ptr CX_DATA
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
func _glMap2f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 ptr CX_DATA
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
func _glMap2f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 ptr CX_DATA
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
func _glMapBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMapBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid1d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid1d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid1f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid1f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid2d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid2d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid2f_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid2f_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib1dARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib1dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 ptr CX_DATA
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib1fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 ptr CX_DATA
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib1fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 ptr CX_DATA
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib2dARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 ptr CX_DATA
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib2dARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 ptr CX_DATA
  arg 16 pick 0 1 2 3 4 0x1700 0x1701
  arg 17 pick 0 1 2 3 4 0x1700 0x1701
  arg 18 pick 0 1 2 3 4 0x1700 0x1701
  arg 19 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib2fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 ptr CX_DATA
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glMapVertexAttrib2fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 ptr CX_DATA
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
  arg 14 pick 0 1 2 3 4 0x1700 0x1701
  arg 15 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialf_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialf_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialfv_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialfv_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glMateriali_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMateriali_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMaterialiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
func _glMatrixMode_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glMatrixMode_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glMatrixMode_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMatrixMode_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMinmax_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMinmax_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultMatrixd_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMultMatrixd_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMultMatrixf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMultMatrixf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMultTransposeMatrixd_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMultTransposeMatrixd_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMultTransposeMatrixf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMultTransposeMatrixf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMultiDrawArrays_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiDrawArrays_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiDrawElementArrayAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiDrawElementArrayAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glNewList_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glNewList_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glNormalPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glNormalPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glOrtho_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glOrtho_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glPNTrianglesiATIX_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPNTrianglesiATIX_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPNTrianglesiATIX_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPNTrianglesiATIX_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPassThrough_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPassThrough_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPixelMapfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelMapfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelMapuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelMapuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelMapusv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelMapusv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glPixelStoref_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelStoref_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelStorei_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelStorei_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelTransferf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelTransferf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelTransferf_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPixelTransferf_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPixelTransferi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelTransferi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPixelZoom_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glPixelZoom_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glPointParameterf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPointParameterf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glPointParameterf_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPointParameterf_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPointParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPointParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
