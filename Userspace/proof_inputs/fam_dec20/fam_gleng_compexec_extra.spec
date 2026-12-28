# FAMILY spec: GLEngine *_CompExec (46 open rows), fork F Dec 20. gen_compexec.py. ctx = display-list ctx (as fr_glColor3d_CompExec.spec v2); alt A hook byte 1, alt B hook byte 0. RUN WITHOUT FNFUZZ_LISTCTX (it overwrites arg 0). FNFUZZ_FLOATARGS=1 for the fp args.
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

func _glEnable_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glEnable_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glDisable_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glDisable_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glClear_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glClear_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glStencilFunc_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glStencilFunc_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glTranslatef_CompExec
  arg 0 ptr CX_CTXA
func _glTranslatef_CompExec
  arg 0 ptr CX_CTXB
func _glTranslated_CompExec
  arg 0 ptr CX_CTXA
func _glTranslated_CompExec
  arg 0 ptr CX_CTXB
func _glAccum_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glAccum_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glActiveTexture_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glActiveTexture_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glAlphaFunc_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glAlphaFunc_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glVertexArrayParameteriEXT_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glVertexArrayParameteriEXT_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glPushAttrib_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glPushAttrib_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glPopAttrib_CompExec
  arg 0 ptr CX_CTXA
func _glPopAttrib_CompExec
  arg 0 ptr CX_CTXB
func _glBlendFunc_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glBlendFunc_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glBlendEquation_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glBlendEquation_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glBlendFuncSeparate_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glBlendFuncSeparate_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glBlendEquationSeparateEXT_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glBlendEquationSeparateEXT_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glClipPlane_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glClipPlane_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 ptr CX_DATA
func _glColor3b_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3b_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3bv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3bv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor3d_CompExec
  arg 0 ptr CX_CTXA
func _glColor3d_CompExec
  arg 0 ptr CX_CTXB
func _glColor3dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor3iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor3s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3ui_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3ui_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3uiv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3uiv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor3us_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3us_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glColor3usv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor3usv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4b_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4b_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4dv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4dv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4i_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4i_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4iv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4iv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glColor4ui_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4ui_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
  arg 4 pick 0 1 2 3 0x1700
func _glColor4usv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glColor4usv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glIndexdv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glIndexdv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glIndexi_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glIndexi_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glIndexs_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glIndexs_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glIndexub_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glIndexub_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glIndexubv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
func _glIndexubv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
func _glColorMaterial_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glColorMaterial_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
func _glSecondaryColor3b_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glSecondaryColor3b_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glSecondaryColor3s_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glSecondaryColor3s_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 3 0x1700
  arg 2 pick 0 1 2 3 0x1700
  arg 3 pick 0 1 2 3 0x1700
func _glSecondaryColor3sv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glSecondaryColor3sv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glSecondaryColor3fv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glSecondaryColor3fv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
func _glSecondaryColor3ubv_CompExec
  arg 0 ptr CX_CTXA
  arg 1 ptr CX_DATA
func _glSecondaryColor3ubv_CompExec
  arg 0 ptr CX_CTXB
  arg 1 ptr CX_DATA
