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

func _glEndNoMat_Exec
  arg 0 ptr EX_CTXAa
func _glEndNoMat_Exec
  arg 0 ptr EX_CTXBa
func _glEndQuery_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glEndQuery_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
func _glEndQuery_ListExec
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
func _glEndQuery_ListExec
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
func _glEndRDirty_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glEndRDirty_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glEnd_Exec
  arg 0 ptr EX_CTXAa
func _glEnd_Exec
  arg 0 ptr EX_CTXBa
func _glEnd_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glEnd_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalCoord1f_ListExec
  arg 0 ptr EX_CTXAa
func _glEvalCoord1f_ListExec
  arg 0 ptr EX_CTXBa
func _glEvalCoord2d_ListExec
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
func _glEvalCoord2d_ListExec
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
func _glEvalMesh1_Exec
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
func _glEvalMesh1_Exec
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
func _glEvalMesh1_ListExec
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
func _glEvalMesh1_ListExec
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
func _glEvalMesh2_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalMesh2_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr CX_DATA
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 0x1700 0x1701
  arg 11 pick 0 1 2 3 4 0x1700 0x1701
  arg 12 pick 0 1 2 3 4 0x1700 0x1701
  arg 13 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint1_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint1_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint1_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint1_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glEvalPoint2_Exec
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
func _glEvalPoint2_Exec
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
func _glEvalPoint2_ListExec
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
func _glEvalPoint2_ListExec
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
func _glFeedbackBuffer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 0x600 0x5ff 0x601 4 3 5
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glFeedbackBuffer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0 0x600 0x5ff 0x601 4 3 5
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8530 0x8531 0x8532 0x84c0 0x84bf 0xb60 0x8529
  arg 3 pick 0 0x8536 0x8535 0x8537
  arg 4 pick 0 0x1907 0x1906 0x1905
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8530 0x8531 0x8532 0x84c0 0x84bf 0xb60 0x8529
  arg 3 pick 0 0x8536 0x8535 0x8537
  arg 4 pick 0 0x1907 0x1906 0x1905
func _glFinalCombinerInputNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x84c1 0x8528 0x852a 0x852f 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishFenceAPPLE_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFinishFenceAPPLE_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8a0b 0x8d41 0x8074 0x8a0a 0x8d40 0x1702 0x8075
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x85b3
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glFinishObjectAPPLE_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFinishObjectAPPLE_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFinishRender_Exec
  arg 0 ptr EX_CTXAa
func _glFinishRender_Exec
  arg 0 ptr EX_CTXBa
func _glFinish_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glFinish_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glFlushRender_Exec
  arg 0 ptr EX_CTXAa
func _glFlushRender_Exec
  arg 0 ptr EX_CTXBa
func _glFlush_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glFlush_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 0x1700 0x1701
func _glFogCoordPointer_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1406 0x140a
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glFogCoordPointer_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1406 0x140a
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
func _glFogCoordfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFogCoordfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFogf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glFogf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glFogfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb66 0xb62 0xb64 0xb65 0xb61 0xb63 0x8450
func _glFogfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb66 0xb62 0xb64 0xb65 0xb61 0xb63 0x8450
func _glFogfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x855a
func _glFogfv_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glFogfv_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb64 0xb62 0xb63 0xb65 0x8450 0xb61 0x8451
  arg 2 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb64 0xb62 0xb63 0xb65 0x8450 0xb61 0x8451
  arg 2 ptr CX_DATA
func _glFogi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x855a
  arg 2 ptr CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xb66 0xb62 0xb64 0xb65 0xb61 0xb63 0x8450
  arg 2 ptr CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xb66 0xb62 0xb64 0xb65 0xb61 0xb63 0x8450
  arg 2 ptr CX_DATA
func _glFogiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x855a
  arg 2 ptr CX_DATA
func _glFramebufferTexture1DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde0
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture1DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0xde0
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8515 0x84f5 0x8514 0x8516 0xde1 0x84f6 5
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 0x20 2
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8515 0x84f5 0x8514 0x8516 0xde1 0x84f6 5
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 0x20 2
func _glFramebufferTexture2DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 4 6
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture3DEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x806f
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 2 0x20
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glFramebufferTexture3DEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x806f
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x1f 2 0x20
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glFrustum_Exec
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
func _glFrustum_Exec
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
func _glGenBuffers_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenBuffers_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFencesAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFencesAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFramebuffersEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenFramebuffersEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenLists_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glGenLists_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glGenProgramsARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenProgramsARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenQueries_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenQueries_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenRenderbuffersEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenRenderbuffersEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenTextures_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenTextures_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenVertexArraysEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenVertexArraysEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff
  arg 2 ptr CX_NAMES
func _glGenerateMipmapEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x806f 0xde0 0x8070 0x8513 0xddf 0xde1 2
func _glGenerateMipmapEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x806f 0xde0 0x8070 0x8513 0xddf 0xde1 2
func _glGetActiveAttribARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveAttribARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveUniformARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetActiveUniformARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 0xffffffff
  arg 5 pick 0 1 2 0xffffffff
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttachedObjectsARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttachedObjectsARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttribLocationARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetAttribLocationARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetBooleanv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetBooleanv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetBufferParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x8765 0x8764 0x8766 0x88bb 0x88bc
  arg 3 ptr CX_DATA
func _glGetBufferParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x8765 0x8764 0x8766 0x88bb 0x88bc
  arg 3 ptr CX_DATA
func _glGetBufferPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88bd
  arg 3 ptr CX_DATA
func _glGetBufferPointerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x88eb 0x88ec 0x8894
  arg 2 pick 0 0x88bd
  arg 3 ptr CX_DATA
func _glGetBufferSubData_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 ptr CX_DATA
func _glGetBufferSubData_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8893 0x8892 0x8894 0x88eb 0x88ec
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 0xffffffff
  arg 4 ptr CX_DATA
func _glGetClipPlane_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x3000 0x2fff 0x3001
func _glGetClipPlane_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x3000 0x2fff 0x3001
func _glGetColorTableParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetColorTableParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetColorTableParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetColorTableParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8000 0x80e1 0x1903 0x1907 0x1908 0x8001 0x80e0
  arg 3 pick 0 0x8032 0x13ff 0x1407 0x8037 0x8361 0x8365 0x8369
  arg 4 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8000 0x80e1 0x1903 0x1907 0x1908 0x8001 0x80e0
  arg 3 pick 0 0x8032 0x13ff 0x1407 0x8037 0x8361 0x8365 0x8369
  arg 4 ptr CX_DATA
func _glGetColorTable_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1902 0x1904 0x80df 7 2 6 8
  arg 3 pick 0 0x13fe 0x1400 0x1406 0x8031 0x8033 0x8036 0x8360
  arg 4 ptr CX_DATA
func _glGetCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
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
func _glGetCombinerInputParameterfvNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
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
func _glGetCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
  arg 5 ptr CX_DATA
func _glGetCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x1906 0x1907
  arg 3 pick 0 0x8523 0x8522 0x8524
  arg 4 pick 0 0x8544 0x8543 0x8542
  arg 5 ptr CX_DATA
func _glGetCombinerStageParameterfvNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x852a 0x8529 0x852b
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCombinerStageParameterfvNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x852a 0x8529 0x852b
  arg 3 ptr CX_DATA
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCompressedTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glGetCompressedTexImage_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glGetConvolutionFilter_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8010 0x800f 0x8011 2
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glGetConvolutionFilter_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8010 0x800f 0x8011 2
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 ptr CX_DATA
func _glGetConvolutionParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8014 0x8016 0x8154
func _glGetConvolutionParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8014 0x8016 0x8154
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8018 0x801a 0x8014 0x8017 0x8019 0x8013
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012 0x8011 0x8010
  arg 2 pick 0 0x8015 0x8018 0x801a 0x8014 0x8017 0x8019 0x8013
func _glGetConvolutionParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x801b 0x8154
func _glGetDoublev_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetDoublev_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetError_Exec
  arg 0 ptr EX_CTXAa
func _glGetError_Exec
  arg 0 ptr EX_CTXBa
func _glGetFinalCombinerInputParameterfvNV_Exec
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
func _glGetFinalCombinerInputParameterfvNV_Exec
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
func _glGetFinalCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
  arg 3 ptr CX_DATA
func _glGetFinalCombinerInputParameterivNV_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8523 0x8522 0x8524
  arg 2 pick 0 0x8544 0x8543 0x8542
  arg 3 ptr CX_DATA
func _glGetFloatv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetFloatv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glGetFramebufferAttachmentParameterivEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8cd4 0x8cd3 0x8cd0 0x8cd1 0x8cd2
  arg 4 ptr CX_DATA
func _glGetFramebufferAttachmentParameterivEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d40
  arg 2 pick 0 0x8ce0 0x8d00 0x8d20 0x8cdf 0x8ce1
  arg 3 pick 0 0x8cd4 0x8cd3 0x8cd0 0x8cd1 0x8cd2
  arg 4 ptr CX_DATA
func _glGetHistogramParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetHistogramParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetHistogram_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8024
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetHistogram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8024
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetInfoLogARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetInfoLogARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetIntegerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetIntegerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetLightfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetLightiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x4000 0x3fff 0x4001 7 6 8
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetMapdv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapdv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
func _glGetMapiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
  arg 3 ptr CX_DATA
func _glGetMapiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0xa02 0xa01 0xa00
  arg 3 ptr CX_DATA
func _glGetMaterialfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
func _glGetMaterialfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
func _glGetMaterialiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetMaterialiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x404 0x405
  arg 2 ptr CX_DATA
  arg 3 ptr CX_DATA
func _glGetMinmaxParameterfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetMinmaxParameterfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetMinmaxParameteriv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
  arg 2 pick 0 0x802f 0x8030
  arg 3 ptr CX_DATA
func _glGetMinmaxParameteriv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
  arg 2 pick 0 0x802f 0x8030
  arg 3 ptr CX_DATA
func _glGetMinmax_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x802e
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetMinmax_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x802e
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 ptr CX_DATA
func _glGetObjectParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetObjectParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glGetObjectParameterivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetObjectParameterivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetPixelMapfv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapfv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapusv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPixelMapusv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x808e 0x8093 0x8090 0x8092 0x845d 0x86ac 0xdf0
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x808e 0x8093 0x8090 0x8092 0x845d 0x86ac 0xdf0
  arg 2 ptr CX_DATA
func _glGetPointerv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xdf3 0x8091 0x8456 0x845e 0x8521 0x86ad 0x8a0e
  arg 2 ptr CX_DATA
func _glGetPolygonStipple_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x20
func _glGetPolygonStipple_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x20
func _glGetProgramEnvParameterdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
func _glGetProgramEnvParameterdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
func _glGetProgramEnvParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
  arg 3 ptr CX_DATA
func _glGetProgramEnvParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
  arg 3 ptr CX_DATA
func _glGetProgramInfoLog_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetProgramInfoLog_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetProgramLocalParameterdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
func _glGetProgramLocalParameterdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
func _glGetProgramLocalParameterfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
  arg 3 ptr CX_DATA
func _glGetProgramLocalParameterfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x100 0x7f 0xff 0x7e 0x80 0xfe
  arg 3 ptr CX_DATA
func _glGetProgramStringARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8628
  arg 3 ptr CX_DATA
func _glGetProgramStringARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8628
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8807 0x880b 0x880f 0x88a1 0x88a4 0x88a8 0x88ac
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8620 0x8621
  arg 2 pick 0 0x8807 0x880b 0x880f 0x88a1 0x88a4 0x88a8 0x88ac
  arg 3 ptr CX_DATA
func _glGetProgramivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x88af 0x88b3 0x88f7 0x8677 0x8806 0x880d 0x880e
  arg 3 ptr CX_DATA
func _glGetProgramiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetProgramiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetQueryObjectiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryObjectuiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8866 0x8865 0x8867
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8914
  arg 2 pick 0 0x8864 0x8865
  arg 3 ptr CX_DATA
func _glGetQueryiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8914
  arg 2 pick 0 0x8864 0x8865
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetRenderbufferParameterivEXT_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8d41
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetSeparableFilter_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8012
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderInfoLog_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderSourceARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 2
  arg 3 ptr CX_DATA
  arg 4 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8b4e
  arg 3 ptr CX_DATA
func _glGetShaderiv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8b4e
  arg 3 ptr CX_DATA
func _glGetString_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1f01 0x1f04 0x1f00 0x1f03 0x8874 0x8875 0x8b8c
func _glGetString_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1f01 0x1f04 0x1f00 0x1f03 0x8874 0x8875 0x8b8c
func _glGetString_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1f02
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
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 3 ptr CX_DATA
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2300 0x8500 0x86de 0x8861
  arg 2 pick 0 0x2201 0x8573 0x858a 0x8592 0x8599 0x2200 0x8571
  arg 3 ptr CX_DATA
func _glGetTexEnviv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8572 0x8582 0x8589 0x8591 0x8598 0xd1c 0x8501
  arg 3 ptr CX_DATA
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
func _glGetTexGendv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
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
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
  arg 3 ptr CX_DATA
func _glGetTexGeniv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x2002 0x2001 0x2000 0x2003
  arg 2 pick 0 0x2502 0x2501 0x2500
  arg 3 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 0x1900 0x1902 0x8000 0x1901 0x1907 0x1908 0x190b
  arg 4 pick 0 0x8032 0x140b 0x1400 0x140c 0x8037 0x8362 0x8364
  arg 5 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8515 0x8514 0x8516
  arg 2 pick 0 0xe 0xd 0xf
  arg 3 pick 0 0x1900 0x1902 0x8000 0x1901 0x1907 0x1908 0x190b
  arg 4 pick 0 0x8032 0x140b 0x1400 0x140c 0x8037 0x8362 0x8364
  arg 5 ptr CX_DATA
func _glGetTexImage_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0x7fff 0x80e0 0x190a 0x7ffe 0x80df 0x80e1
  arg 4 pick 0 0x8369 0x85ba 0x13ff 0x1401 0x8031 0x8033 0x8036
  arg 5 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x85b8
  arg 3 ptr CX_DATA
func _glGetTexParameterPointervAPPLE_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x85b8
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
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8645
  arg 3 ptr CX_DATA
func _glGetVertexAttribPointervARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8645
  arg 3 ptr CX_DATA
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a05 0x8a07 0x8622 0x8623 0x886a 0x8a03 0x8a09
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xf 0xe 0x10
  arg 2 pick 0 0x8626 0x8a06 0x8a08 0x8624 0x8625 0x8a02 0x8a04
func _glGetVertexAttribfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a05 0x8a07 0x8622 0x8623 0x886a 0x8a03 0x8a09
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8623 0x8626 0x8a06 0x8a08 0x8622 0x8625 0x886a
  arg 3 ptr CX_DATA
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 0x8623 0x8626 0x8a06 0x8a08 0x8622 0x8625 0x886a
  arg 3 ptr CX_DATA
func _glGetVertexAttribivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x8a02 0x8a04 0x8a05 0x8a07 0x886b 0x889f 0x8a03
  arg 3 ptr CX_DATA
func _glHint_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0xc53 0xc52 0x80f0 0x8534 0xc50 0xc51 0xc54
  arg 2 pick 0 0x1100 0x10ff 0x1101 2 3
func _glHint_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0xc53 0xc52 0x80f0 0x8534 0xc50 0xc51 0xc54
  arg 2 pick 0 0x1100 0x10ff 0x1101 2 3
func _glHint_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x80f1 0x8192 0x84ef 0x8535 0x85b1 0x8b8b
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
  arg 2 pick 0 0x20001 0x20000 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glHistogram_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 0x20001 0x20000 2
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
