# FAMILY spec: GLEngine *_Exec / *_ListExec (80 open rows), fork F Dec 20 (gen_exec.py). ctx = GL context: +0x4a10 short (alt A: >= 0x8000 so `-1 < (short)` fails -> state OK path; alt B: 0..0x7fff), +0x7574 error latch, +0x53e8 list header, +0x4de0/+0x4df8 hook, objfill block at +0x5000. Args typed from decompiled parameter names (pointer-like -> CX_DATA). RUN WITHOUT FNFUZZ_LISTCTX. NOT emulator-verified.
type EX_O5430 0x40 share
  ptr 0x20 EX_OBJ360
type EX_OBJ4E0 0x4e0 share
  randfill 0 0x4e0 0x40
type EX_OBJ360 0x360 share
  randfill 0 0x360 0x40
type EX_OBJ660 0x660 share
  randfill 0 0x660 0x40
type EX_OBJ240 0x240 share
  randfill 0 0x240 0x40
type EX_OBJF0 0xf0 share
  randfill 0 0xf0 0x40
type EX_RINF 0x120 share
  u32 0x44 1 3
  u8 0x79 0 1
  randfill 0x80 0x40 0x40000000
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
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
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
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXAb 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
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
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type EX_CTXBa 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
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
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type EX_CTXBb 0x5600
  fnq 0x4884 4 0 1
  fnq 0x28 5 0 1
  fnq 0x4de0 6 0 1
  fnq 0x4a08 7 0 1
  fnq 0x49e0 8 0 1
  fnq 0x49e4 9 0 1
  fnq 0x49e8 10 0 1
  fnq 0x49ec 11 0 1
  fnq 0x49f0 8 0 1
  fnq 0x49f4 9 0 1
  fnq 0x49f8 10 0 1
  fnq 0x49fc 11 0 1
  fnq 0x4a00 8 0 1
  fnq 0x4a04 9 0 1
  fnq 0x4788 10 0 1
  fnq 0x4710 11 0 1
  fnq 0x470c 8 0 1
  fnq 0x47ac 9 0 1
  fnq 0x46ac 10 0 1
  fnq 0x481c 11 0 1
  fnq 0x46a8 8 0 1
  fnq 0x46a4 9 0 1
  fnq 0x4810 10 0 1
  fnq 0x4894 11 0 1
  fnq 0x4700 8 0 1
  fnq 0x4718 9 0 1
  fnq 0x469c 10 0 1
  fnq 0x4704 11 0 1
  fnq 0x46f0 8 0 1
  fnq 0x47b4 9 0 1
  fnq 0x46f4 10 0 1
  fnq 0x47dc 11 0 1
  fnq 0x479c 8 0 1
  fnq 0x47bc 9 0 1
  fnq 0x46a0 10 0 1
  fnq 0x46fc 11 0 1
  fnq 0x46f8 8 0 1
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
  ptr 0x468c EX_RINF
  ptr 0x5430 EX_O5430
  ptr 0x5420 EX_OBJ4E0
  ptr 0x4a60 EX_OBJ360
  ptr 0x4684 EX_OBJ660
  ptr 0x4dd0 EX_OBJ240
  ptr 0x2e58 EX_OBJ240
  ptr 0x4dd4 EX_OBJ240
  ptr 0x744c EX_OBJF0
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

func _glBlendColor_Exec
  arg 0 ptr EX_CTXAa
func _glBlendColor_Exec
  arg 0 ptr EX_CTXBa
func _glBlendEquation_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8006 0x8009 0x800c 0x877d 0x8005 0x8007 0x8008
func _glBlendEquation_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8006 0x8009 0x800c 0x877d 0x8005 0x8007 0x8008
func _glBlendEquation_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x800a 0x800b 0x877c 0x877e 2 3
func _glBlendFuncSeparate_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x300 0x309 0x8001 0x2ff 0x308 0x8000 0x8002
  arg 2 pick 0 0x300 0x308 0x8001 0x2ff 0x307 0x8000 0x8002
  arg 3 pick 0 0x2ff 0x309 0x8001 0x2fe 0x300 0x308 0x8000
  arg 4 pick 0 0x300 0x308 0x8001 0x2ff 0x307 0x8000 0x8002
func _glBlendFuncSeparate_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x300 0x309 0x8001 0x2ff 0x308 0x8000 0x8002
  arg 2 pick 0 0x300 0x308 0x8001 0x2ff 0x307 0x8000 0x8002
  arg 3 pick 0 0x2ff 0x309 0x8001 0x2fe 0x300 0x308 0x8000
  arg 4 pick 0 0x300 0x308 0x8001 0x2ff 0x307 0x8000 0x8002
func _glBlendFuncSeparate_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 2 3 4
  arg 2 pick 0 2 3 4
  arg 3 pick 0 0x8002 2 3 4
  arg 4 pick 0 2 3 4
func _glClearAccum_Exec
  arg 0 ptr EX_CTXAa
func _glClearAccum_Exec
  arg 0 ptr EX_CTXBa
func _glClearDepth_Exec
  arg 0 ptr EX_CTXAa
func _glClearDepth_Exec
  arg 0 ptr EX_CTXBa
func _glClearIndex_Exec
  arg 0 ptr EX_CTXAa
func _glClearIndex_Exec
  arg 0 ptr EX_CTXBa
func _glCompressedTexImage1D_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0x83f0 0x83f3 0x8837 0x83ef 0x83f2 0x83f4
func _glCompressedTexImage1D_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 0x83f0 0x83f3 0x8837 0x83ef 0x83f2 0x83f4
func _glCompressedTexSubImage1D_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x83f0 0x83f3 0x8837 0x83ef 0x83f2 0x83f4
func _glCompressedTexSubImage1D_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 0x83f0 0x83f3 0x8837 0x83ef 0x83f2 0x83f4
func _glIndexi_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexi_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexs_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexs_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexub_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glIndexub_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glLineWidth_Exec
  arg 0 ptr EX_CTXAa
func _glLineWidth_Exec
  arg 0 ptr EX_CTXBa
func _glLogicOp_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1500 0x14ff 0x1501
func _glLogicOp_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1500 0x14ff 0x1501
func _glMapGrid2d_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glMapGrid2d_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
func _glMinmax_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glMinmax_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glMultiTexCoord1dv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1dv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord1s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord2s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord3s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4fv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glMultiTexCoord4fv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr CX_DATA
func _glMultiTexCoord4i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glMultiTexCoord4s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3b_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3b_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3iv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glNormal3iv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glNormal3s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glNormal3s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glPixelZoom_Exec
  arg 0 ptr EX_CTXAa
func _glPixelZoom_Exec
  arg 0 ptr EX_CTXBa
func _glPolygonOffset_Exec
  arg 0 ptr EX_CTXAa
func _glPolygonOffset_Exec
  arg 0 ptr EX_CTXBa
func _glPopAttrib_ListExec
  arg 0 ptr EX_CTXAa
func _glPopAttrib_ListExec
  arg 0 ptr EX_CTXBa
func _glScissor_ListExec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glScissor_ListExec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glSecondaryColor3b_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3b_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3ub_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3ub_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3ui_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3ui_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3us_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glSecondaryColor3us_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glShadeModel_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x1d00 0x1cff 0x1d01
func _glShadeModel_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x1d00 0x1cff 0x1d01
func _glTexCoord1dv_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord1dv_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoord1i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord1i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord1s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord1s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord2f_Exec
  arg 0 ptr EX_CTXAa
func _glTexCoord2f_Exec
  arg 0 ptr EX_CTXBa
func _glTexCoord2i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord2i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord2s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord2s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord3i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord3i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord4i_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord4i_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord4s_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord4s_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glTexCoord4sv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 ptr CX_DATA
func _glTexCoord4sv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 ptr CX_DATA
func _glTexGend_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexGend_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexGenf_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexGenf_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glTexGeni_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glTexGeni_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glTexGeniv_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glTexGeniv_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr CX_DATA
func _glVertexAttrib1sARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1sARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib1svARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib1svARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib2fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2sARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2sARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib2svARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib2svARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib3fARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3fARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3sARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3sARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib3svARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib3svARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NbvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NbvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NsvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NsvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NubARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4NubARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4NubvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NubvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NuivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NuivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NusvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4NusvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4bvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4bvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4ivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4ivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4sARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4sARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
func _glVertexAttrib4svARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4svARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4uivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glVertexAttrib4uivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x10 0xf
  arg 2 ptr CX_DATA
func _glWeightdvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
func _glWeightdvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
func _glWeightfvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWeightfvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWeightsvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
  arg 2 ptr CX_DATA
func _glWeightsvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
  arg 2 ptr CX_DATA
func _glWeightubvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glWeightubvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _glWeightuivARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWeightuivARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 4 3 5
  arg 2 ptr CX_DATA
func _glWeightusvARB_Exec
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
  arg 2 ptr CX_DATA
func _glWeightusvARB_Exec
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 0xffffffff 3 4 5
  arg 2 ptr CX_DATA
