# Valid-input specs for the stock-normal-low *v / pointer CompExec rows (fork F, Dec 19). ctx = VXLVCTX (list ctx with the vertex slots), pointer args = VXDATA (0x40 bytes, float-range random) or PSBUF (0x80 bytes).
type PSBUF 0x80
  randfill 0 0x80 64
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
func _glColor3bv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor3dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor3sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor3uiv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor3usv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor4bv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor4dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor4sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor4uiv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glColor4usv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glIndexdv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glIndexubv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3ubv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3uiv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glSecondaryColor3usv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glPolygonStipple_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr PSBUF
func _glTexCoord1dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord1iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord1sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord2dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord2fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord2iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord3dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord3fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord3iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord4dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glMultiTexCoord1dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord1fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord1iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord1sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord2dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord2fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord2sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord3fv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord3iv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord3sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glMultiTexCoord4dv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x84c0 0x84c1 0x84c2 0x84c3 0x84c7 0x84df
  arg 2 ptr VXDATA
func _glTexCoord2sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexCoord4sv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 ptr VXDATA
func _glTexEnvfv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x2300 0x8500 0x8861
  arg 2 pick 0x2200 0x2201 0x2202 0x8570 0x8571 0x8572 0x8573 0x8576 0x8577
  arg 3 ptr VXDATA
func _glTexGeniv_CompExec
  arg 0 ptr VXLVCTX
  arg 1 pick 0x2000 0x2001 0x2002 0x2003
  arg 2 pick 0x2500 0x2501 0x2502
  arg 3 ptr VXDATA
