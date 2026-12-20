# FAMILY spec: GLEngine *_Exec / *_ListExec (594 open rows), fork F Dec 20 (gen_exec.py). ctx = GL context: +0x4a10 short (alt A: >= 0x8000 so `-1 < (short)` fails -> state OK path; alt B: 0..0x7fff), +0x7574 error latch, +0x53e8 list header, +0x4de0/+0x4df8 hook, objfill block at +0x5000. Args typed from decompiled parameter names (pointer-like -> CX_DATA). RUN WITHOUT FNFUZZ_LISTCTX. NOT emulator-verified.
type EX_SHP 0x8040
  u8 0x8024 0 1
type CX_DATA 0x100
  randfill 0 0x100 0x40000000
type CX_NAMES 0x40
  pick 0x0 0 1 2 5
  pick 0x4 0 1 2 5
  pick 0x8 0 1 2 5
  pick 0xc 0 1 2 5
  pick 0x10 0 1 2 5
  pick 0x14 0 1 2 5
  pick 0x18 0 1 2 5
  pick 0x1c 0 1 2 5
  pick 0x20 0 1 2 5
  pick 0x24 0 1 2 5
  pick 0x28 0 1 2 5
  pick 0x2c 0 1 2 5
  pick 0x30 0 1 2 5
  pick 0x34 0 1 2 5
  pick 0x38 0 1 2 5
  pick 0x3c 0 1 2 5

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
  ptr 0x5148 EX_SHP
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
  ptr 0x5148 EX_SHP
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type EX_CTXBa 0x5600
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
  ptr 0x5148 EX_SHP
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
  ptr 0x5148 EX_SHP
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

func _glIndexPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glIndexPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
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
  arg 1 pick 0 0xb53 0xb51 0xb52 0xb54 0x81f8 0x85b0
func _glLightModelfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb53 0xb51 0xb52 0xb54 0x81f8 0x85b0
func _glLightModeli_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb52 0xb51 0xb53 0x81f8 0x85b0
  arg 2 ptr CX_DATA
func _glLightModeli_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb52 0xb51 0xb53 0x81f8 0x85b0
  arg 2 ptr CX_DATA
func _glLightModeliv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb53 0xb51 0xb52 0xb54 0x81f8 0x85b0
  arg 2 ptr CX_DATA
func _glLightModeliv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb53 0xb51 0xb52 0xb54 0x81f8 0x85b0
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
  arg 1 pick 0 0x100 0xff 0xfe
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glLineStipple_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x100 0xff 0xfe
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
  arg 1 pick 0 2
  arg 2 pick 0 1 2 0xffffffff
func _glLockArraysEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 2
  arg 2 pick 0 1 2 0xffffffff
func _glLogicOp_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1500 0x14ff 0x1501
func _glLogicOp_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1500 0x14ff 0x1501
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
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88b8 0x88b7 0x88b9 2 3
func _glMapBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88b8 0x88b7 0x88b9 2 3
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
  arg 1 pick 0 0x1702 0x1701 0x850a 0x1700 0x1800 0x850b 0x871c
func _glMatrixMode_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1702 0x1701 0x850a 0x1700 0x1800 0x850b 0x871c
func _glMatrixMode_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8721 0x8724 0x88b8 0x88c0 0x871b 0x871d 0x8720
func _glMatrixMode_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMatrixMode_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMinmax_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMinmax_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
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
  arg 2 pick 0 0x1300 0x12ff 0x1301
func _glNewList_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 0x1300 0x12ff 0x1301
func _glNormalPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glNormalPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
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
  arg 1 pick 0 0x6094 0x6093 0x6092
  arg 2 ptr CX_DATA
func _glPNTrianglesiATIX_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x6094 0x6093 0x6092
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
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glPixelMapfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glPixelMapuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glPixelMapuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glPixelMapusv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glPixelMapusv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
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
  arg 1 pick 0 0xcf5 0xd04 0x806b 0x806d 0xcf1 0xcf3 0xcf4
  arg 2 ptr CX_DATA
func _glPixelStorei_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xcf5 0xd04 0x806b 0x806d 0xcf1 0xcf3 0xcf4
  arg 2 ptr CX_DATA
func _glPixelStorei_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xd02 0xd03 0x806c 0xcf0 0xcf2 0xd00 0xd01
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
  arg 1 pick 0 0xd12 0xd15 0xd19 0xd1d 0x801d 0x8020 0x8022
  arg 2 ptr CX_DATA
func _glPixelTransferi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xd12 0xd15 0xd19 0xd1d 0x801d 0x8020 0x8022
  arg 2 ptr CX_DATA
func _glPixelTransferi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x80b5 0x80b8 0x80bb 0x8711 0x8715 0x8718 0xd11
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
  arg 1 pick 0 0x8127 0x8128 0x8129 0x60b3 0x8126 0x8863
func _glPointParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8127 0x8128 0x8129 0x60b3 0x8126 0x8863
func _glPointParameterfv_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPointParameterfv_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPointParameteriARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8128 0x8127 0x60b3 0x8126 0x8863
  arg 2 ptr CX_DATA
func _glPointParameteriARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8128 0x8127 0x60b3 0x8126 0x8863
  arg 2 ptr CX_DATA
func _glPointParameteriARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPointParameteriARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPointParameterivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8127 0x8128 0x8129 0x60b3 0x8126 0x8863
  arg 2 ptr CX_DATA
func _glPointParameterivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8127 0x8128 0x8129 0x60b3 0x8126 0x8863
  arg 2 ptr CX_DATA
func _glPointSize_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPointSize_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPolygonMode_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x405 0x404 0x406 0x408
  arg 2 pick 0 0x1b00 0x1aff 0x1b01 2 3
func _glPolygonMode_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x405 0x404 0x406 0x408
  arg 2 pick 0 0x1b00 0x1aff 0x1b01 2 3
func _glPolygonStipple_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x20
func _glPolygonStipple_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x20
func _glPolygonStipple_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glPolygonStipple_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glPopAttrib_Exec
  arg 0 ptr EX_CTXAa
func _glPopAttrib_Exec
  arg 0 ptr EX_CTXBa
func _glPopClientAttrib_Exec
  arg 0 ptr EX_CTXAa
func _glPopClientAttrib_Exec
  arg 0 ptr EX_CTXBa
func _glPopMatrix_Exec
  arg 0 ptr EX_CTXAa
func _glPopMatrix_Exec
  arg 0 ptr EX_CTXBa
func _glPopMatrix_ListExec
  arg 0 ptr EX_CTXAa
func _glPopMatrix_ListExec
  arg 0 ptr EX_CTXBa
func _glPopName_Exec
  arg 0 ptr EX_CTXAa
func _glPopName_Exec
  arg 0 ptr EX_CTXBa
func _glPrioritizeTextures_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glPrioritizeTextures_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glProgramEnvParameter4dARB_Exec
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
func _glProgramEnvParameter4dARB_Exec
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
func _glProgramEnvParameter4dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
func _glProgramEnvParameter4dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
func _glProgramEnvParameter4fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glProgramEnvParameter4fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glProgramEnvParameter4fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
  arg 3 ptr CX_DATA
func _glProgramEnvParameter4fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
  arg 3 ptr CX_DATA
func _glProgramEnvParameter4fvARB_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glProgramEnvParameter4fvARB_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glProgramLocalParameter4dARB_Exec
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
func _glProgramLocalParameter4dARB_Exec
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
func _glProgramLocalParameter4dvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
func _glProgramLocalParameter4dvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
func _glProgramLocalParameter4fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glProgramLocalParameter4fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glProgramLocalParameter4fvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
  arg 3 ptr CX_DATA
func _glProgramLocalParameter4fvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x80 0x7f 0xff
  arg 3 ptr CX_DATA
func _glProgramStringARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8200 0x8621 0x8804
  arg 2 pick 0 0x8875
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glProgramStringARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8200 0x8621 0x8804
  arg 2 pick 0 0x8875
  arg 3 pick 0 2
  arg 4 ptr CX_DATA
func _glPushAttrib_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPushAttrib_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPushClientAttrib_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPushClientAttrib_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glPushMatrix_Exec
  arg 0 ptr EX_CTXAa
func _glPushMatrix_Exec
  arg 0 ptr EX_CTXBa
