# FAMILY spec: GLEngine *_CompExec (116 open rows), fork F Dec 20. gen_compexec.py. ctx = display-list ctx (as fr_glColor3d_CompExec.spec v2); alt A hook byte 1, alt B hook byte 0. RUN WITHOUT FNFUZZ_LISTCTX (it overwrites arg 0). FNFUZZ_FLOATARGS=1 for the fp args.
type CX_DATA 0x80
  randfill 0 0x80 0x40000000
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000
type CX_CTXA 0x5600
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
  u16 0x4a10 0 65535
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type CX_CTXB 0x5600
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
  u16 0x4a10 0 65535
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

func _glMaterialfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glMaterialfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glColor4f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glBegin_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glBegin_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glVertex3d_CompExec
  arg 0 ptr CX_CTXA
func _glVertex3d_CompExec
  arg 0 ptr CX_CTXB
func _glEnd_CompExec
  arg 0 ptr CX_CTXA
func _glEnd_CompExec
  arg 0 ptr CX_CTXB
func _glVertex3f_CompExec
  arg 0 ptr CX_CTXA
func _glVertex3f_CompExec
  arg 0 ptr CX_CTXB
func _glRotated_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRotated_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glBitmap_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
func _glBitmap_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
func _glBlendColor_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glBlendColor_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glClearAccum_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glClearAccum_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glClearColor_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glClearColor_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor3f_CompExec
  arg 0 ptr CX_CTXA
func _glColor3f_CompExec
  arg 0 ptr CX_CTXB
func _glColor3fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor3ubv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3ubv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4ub_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4ub_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4ubv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4ubv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glIndexfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glIndexfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glCallList_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glCallList_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glEvalCoord1d_CompExec
  arg 0 ptr CX_CTXA
func _glEvalCoord1d_CompExec
  arg 0 ptr CX_CTXB
func _glEvalCoord1dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glEvalCoord1dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glEvalCoord1f_CompExec
  arg 0 ptr CX_CTXA
func _glEvalCoord1f_CompExec
  arg 0 ptr CX_CTXB
func _glEvalCoord1fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glEvalCoord1fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glEvalCoord2d_CompExec
  arg 0 ptr CX_CTXA
func _glEvalCoord2d_CompExec
  arg 0 ptr CX_CTXB
func _glEvalCoord2dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glEvalCoord2dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glEvalCoord2f_CompExec
  arg 0 ptr CX_CTXA
func _glEvalCoord2f_CompExec
  arg 0 ptr CX_CTXB
func _glEvalCoord2fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glEvalCoord2fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glEvalPoint1_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glEvalPoint1_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glEvalPoint2_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glEvalPoint2_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glSetFenceAPPLE_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glSetFenceAPPLE_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glFrustum_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
func _glFrustum_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
func _glConvolutionParameterf_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glConvolutionParameterf_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glConvolutionParameterfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glConvolutionParameterfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glConvolutionParameteri_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glConvolutionParameteri_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glMap2d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
  arg 16 pick 0 1 2 3 0x1700
  arg 17 pick 0 1 2 3 0x1700
  arg 18 pick 0 1 2 3 0x1700
func _glMap2d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
  arg 16 pick 0 1 2 3 0x1700
  arg 17 pick 0 1 2 3 0x1700
  arg 18 pick 0 1 2 3 0x1700
func _glMap2f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
func _glMap2f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
func _glMapVertexAttrib2fARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
func _glMapVertexAttrib2fARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
func _glMapVertexAttrib2dARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
  arg 16 pick 0 1 2 3 0x1700
  arg 17 pick 0 1 2 3 0x1700
  arg 18 pick 0 1 2 3 0x1700
  arg 19 pick 0 1 2 3 0x1700
func _glMapVertexAttrib2dARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
  arg 14 pick 0 1 2 3 0x1700
  arg 15 pick 0 1 2 3 0x1700
  arg 16 pick 0 1 2 3 0x1700
  arg 17 pick 0 1 2 3 0x1700
  arg 18 pick 0 1 2 3 0x1700
  arg 19 pick 0 1 2 3 0x1700
func _glMapGrid1f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glMapGrid1f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glMapGrid2f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
func _glMapGrid2f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
func _glMapGrid2d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
func _glMapGrid2d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
func _glOrtho_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
func _glOrtho_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
  arg 12 pick 0 1 2 3 0x1700
  arg 13 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4dARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4dARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4dvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4dvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4fARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramEnvParameter4fARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4dARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4dARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4dvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4dvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4fARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glProgramLocalParameter4fARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
func _glPNTrianglesfATIX_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glPNTrianglesfATIX_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glRasterPos4d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRasterPos4d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRasterPos4f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRasterPos4f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRectd_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRectd_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRectf_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRectf_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRectdv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRectdv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRectfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRectfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRectsv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRectsv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glRotatef_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glRotatef_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glUniform4fARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glUniform4fARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glUniform4ivARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glUniform4ivARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glUniformMatrix3fvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glUniformMatrix3fvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glUniformMatrix4fvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glUniformMatrix4fvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glCompressedTexImage3D_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
func _glCompressedTexImage3D_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
func _glCompressedTexImage2D_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
func _glCompressedTexImage2D_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
func _glCompressedTexImage1D_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
func _glCompressedTexImage1D_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
func _glCompressedTexSubImage3D_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
func _glCompressedTexSubImage3D_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
  arg 10 pick 0 1 2 3 0x1700
  arg 11 pick 0 1 2 3 0x1700
func _glCompressedTexSubImage2D_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
func _glCompressedTexSubImage2D_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
  arg 6 pick 0 1 2 3 0x1700
  arg 7 pick 0 1 2 3 0x1700
  arg 8 pick 0 1 2 3 0x1700
  arg 9 pick 0 1 2 3 0x1700
func _glTexCoord4d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glTexCoord4d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glTexCoord1fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glTexCoord1fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glTexCoord4f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glTexCoord4f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glTexCoord4iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glTexCoord4iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glMultiTexCoord4d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glMultiTexCoord4d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glMultiTexCoord4f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glMultiTexCoord4f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glTexGendv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexGendv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexGenfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexGenfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexParameterf_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glTexParameterf_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glTexParameterfv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexParameterfv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexParameteri_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glTexParameteri_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glTexParameteriv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glTexParameteriv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 ptr CX_DATA
func _glVertex2d_CompExec
  arg 0 ptr CX_CTXA
func _glVertex2d_CompExec
  arg 0 ptr CX_CTXB
func _glVertex2dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex2dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex3dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex3dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex4d_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4d_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex4dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex2f_CompExec
  arg 0 ptr CX_CTXA
func _glVertex2f_CompExec
  arg 0 ptr CX_CTXB
func _glVertex2fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex2fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex3fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex3fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex4f_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4f_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex4fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex2i_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertex2i_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertex2iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex2iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex3i_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glVertex3i_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glVertex3iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex3iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex4i_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4i_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex4iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex2s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertex2s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertex2sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex2sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex3s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glVertex3s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glVertex3sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex3sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glVertex4s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertex4sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glVertex4sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glArrayElement_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glArrayElement_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glDrawArrays_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glDrawArrays_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glDrawRangeElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glDrawRangeElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glDrawElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glDrawElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glMultiDrawElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glMultiDrawElementArrayAPPLE_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glVertexAttrib4fARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glVertexAttrib4fARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glVertexAttrib4dARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glVertexAttrib4dARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
  arg 5 pick 0 1 2 3 0x1700
func _glVertexAttrib1fvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib1fvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib2svARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib2svARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib4uivARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib4uivARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib4NbvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexAttrib4NbvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glViewport_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glViewport_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glWindowPos2dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glWindowPos2dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glWindowPos2iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glWindowPos2iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glWindowPos2sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glWindowPos2sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
