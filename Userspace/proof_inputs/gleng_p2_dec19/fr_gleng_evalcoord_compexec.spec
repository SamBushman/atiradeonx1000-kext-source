# EvalCoord{1d,1f,2d,2f}_CompExec + Color3ub_CompExec directed spec (fork F, Dec 19; decoded from the stock image). EvalCoord*_CompExec = append the double to the display list (bl 647f8 -> 392ec on the list block at ctx+0x53e8) then tail-call _glEvalCoord*_Exec(ctx, float). The Exec starts with c8830(ctx): ctx+0x7450 NULL -> import allocation (not available in the plain harness = the stock-normal 0), else the evaluator state block; then lha ctx+0x4a10 < 0 (outside Begin/End) returns at once. So: ctx = list ctx (DPCTX shape) + ctx+0x7450 -> a 0x9e00-byte state block + ctx+0x4a10 = -1. The 3 blocks of each CompExec row are all in the wrapper, so completion is enough. A second alternative has ctx+0x4a10 >= 0 (inside Begin) with all map flags (ctx+0x7515, +0x7516, +0x751c) 0 so the Exec body runs the record-buffer path; it needs ctx+0x4858/+0x485c (record buffer cursor/end) valid. UNRUN.
type EVT 0x1000
type EVH 0x8000
  u32 0x10 0 0
  ptr 0x14 EVT
  set 0x18 0x400
type EVST 0x9e00
type EVCTX 0x8000
  fnrecw 0x4884
  fnrecw 0x28
  rand 0x20
  rand 0x24
  ptr 0x53e8 EVH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  ptr 0x7450 EVST
  set 0x4a10 0xffff0000
type EVCTXB 0x8000
  fnrecw 0x4884
  fnrecw 0x28
  rand 0x20
  rand 0x24
  ptr 0x4860 EVT
  pick 0x4a0c 0
  ptr 0x53e8 EVH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  ptr 0x7450 EVST
  set 0x4a10 0
  set 0x4858 0x1000
  set 0x485c 0x2000
  ptr 0x4de0 EVT
  set 0x4df8 0
  set 0x7515 0
  set 0x7516 0
  set 0x751c 0
type VXTAB 0x400
  randfill 0 0x400 0x40000000
type VXDATA 0x40
  randfill 0 0x40 0x40000000
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXCTX 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 1
  u16 0x4a10 0 65535
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
type VXVCTX 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
type VALCTX 0x5600
  fnrecw 0x4884
  set 0x4858 0x1000
  set 0x485c 0x2000
  ptr 0x4de0 EVT
  set 0x4df8 0
  rand 0x20
  rand 0x24
  pick 0x7574 0 0x501
type VXLCTX 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type VXLVCTX 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
func _glEvalCoord1d_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord1d_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord1d_CompExec
  arg 0 ptr EVCTXB
func _glEvalCoord1f_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord1f_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord1f_CompExec
  arg 0 ptr EVCTXB
func _glEvalCoord2d_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord2d_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord2d_CompExec
  arg 0 ptr EVCTXB
func _glEvalCoord2f_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord2f_CompExec
  arg 0 ptr EVCTX
func _glEvalCoord2f_CompExec
  arg 0 ptr EVCTXB
type C3CTX 0x8000
  fnrecw 0x4884
  fnrecw 0x28
  rand 0x20
  rand 0x24
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  ptr 0x4674 VXTAB
  pick 0x4df8 0 0x01000000
  fnrecp 0x4de0
func _glColor3ub_CompExec
  arg 0 ptr C3CTX
  arg 1 int 0 255
  arg 2 int 0 255
  arg 3 int 0 255
