# FAMILY spec: GLEngine _gle*/_Comp internals from H's rerun-gate failure list (29 rows), fork F Dec 28. Hand-written arg models; ctx args use EX_CTXAa/EX_CTXBa. RUN WITHOUT FNFUZZ_LISTCTX, FNFUZZ_ARENA_KB=320, FLOATARGS=1.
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

type GI_BUF 0x400 share
  randfill 0 0x400 0x40000000
type GI_VERT 0x2000 share
  randfill 0 0x2000 0x40000000
type GI_PLIST 0x80 share
  ptr 0x0 GI_VERT
  ptr 0x4 GI_VERT
  ptr 0x8 GI_VERT
  ptr 0xc GI_VERT
  ptr 0x10 GI_VERT
  ptr 0x14 GI_VERT
  ptr 0x18 GI_VERT
  ptr 0x1c GI_VERT
  ptr 0x20 GI_VERT
  ptr 0x24 GI_VERT
  ptr 0x28 GI_VERT
  ptr 0x2c GI_VERT
  ptr 0x30 GI_VERT
  ptr 0x34 GI_VERT
  ptr 0x38 GI_VERT
  ptr 0x3c GI_VERT
func _gleBeginLineStripRenderTCL
  arg 0 ptr EX_CTXAa
func _gleBeginLineStripRenderTCL
  arg 0 ptr EX_CTXBa
func _gleBeginQuadsSelectFeedback
  arg 0 ptr EX_CTXAa
func _gleBeginQuadsSelectFeedback
  arg 0 ptr EX_CTXBa
func _gleInvertMatrices
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 0xff 0xffffffff
func _gleInvertMatrices
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 0xff 0xffffffff
func _glRasterPos3s_Comp
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 0x7fff 0x8000 0xffff
  arg 2 pick 0 1 0x7fff 0x8000 0xffff
  arg 3 pick 0 1 0x7fff 0x8000 0xffff
func _glRasterPos3s_Comp
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 0x7fff 0x8000 0xffff
  arg 2 pick 0 1 0x7fff 0x8000 0xffff
  arg 3 pick 0 1 0x7fff 0x8000 0xffff
func _gleGetSeparableFilter
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1
  arg 2 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 3 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 4 ptr GI_BUF
  arg 5 ptr GI_BUF
func _gleGetSeparableFilter
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1
  arg 2 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 3 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 4 ptr GI_BUF
  arg 5 ptr GI_BUF
func _gleCullPolygonStack
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1
  arg 4 ptr GI_BUF
func _gleCullPolygonStack
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1
  arg 4 ptr GI_BUF
func _gleFeedbackLineLoop
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1 2
func _gleFeedbackLineLoop
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1 2
func _gleFeedbackLinesPtr
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1 2
func _gleFeedbackLinesPtr
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1 2
func _gleFeedbackPoints
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleFeedbackPoints
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleFeedbackPointsPtr
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleFeedbackPointsPtr
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleImagingPackData
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 3 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 4 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 5 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 6 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 7 ptr GI_BUF
  arg 8 ptr GI_BUF
func _gleImagingPackData
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 3 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 4 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 5 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 6 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 7 ptr GI_BUF
  arg 8 ptr GI_BUF
func _gleSelectLineStrip
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectLineStrip
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPoints
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPoints
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectTriangles
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectTriangles
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
func _gleSelectLinesPtr
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSelectLinesPtr
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPointsPtr
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPointsPtr
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPolygonPtr
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSelectPolygonPtr
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_PLIST
  arg 2 pick 0 1 2 3 4 5
func _gleSetFunctionIDToList
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_BUF
  arg 2 ptr GI_BUF
func _gleSetFunctionIDToList
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_BUF
  arg 2 ptr GI_BUF
func _gleFloatFilter3
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
  arg 2 pick 0 1 2 4
  arg 3 pick 0 4 8 0x10
  arg 4 pick 0 4 8 0x10
  arg 5 pick 0 4 8 0x10
func _gleGetTransposeMatrixd
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
func _gleImageSize
  arg 0 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 1 pick 0 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 3 pick 0 1 2 3 4 8 0x10 0xffffffff
func _gleLoadMatrixf
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
func _gleMakeIdentityMatrix
  arg 0 ptr GI_BUF
func _gleMap1Vertex3fLoad
  arg 0 pick 0
  arg 1 pick 0
  arg 2 pick 0
  arg 3 pick 0 3 4
  arg 4 pick 0 1 2 3 4
  arg 5 ptr GI_BUF
  arg 6 ptr GI_BUF
func _gleMultMatrixd
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
  arg 2 ptr GI_BUF
func _gleMultTransposeMatrix
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
  arg 2 ptr GI_BUF
func _glePreEvaluateWithDeriv
  arg 0 pick 0
  arg 1 pick 0 1 2 3 4
  arg 2 pick 0
  arg 3 ptr GI_BUF
  arg 4 ptr GI_BUF
func _gleRowBytes
  arg 0 pick 0 0x1903 0x1906 0x1907 0x1908 0x1909 0x190a 0x80e0 0x80e1
  arg 1 pick 0 0x1a00 0x1400 0x1401 0x1402 0x1403 0x1404 0x1405 0x1406
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
func _gleSetVertexSubmitFunc
  arg 0 ptr EX_CTXAa
  arg 1 pick 0
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
func _gleSetVertexSubmitFunc
  arg 0 ptr EX_CTXBa
  arg 1 pick 0
  arg 2 pick 0
  arg 3 pick 0
  arg 4 pick 0
  arg 5 pick 0
func _gleShortFilter2
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
  arg 2 pick 0 1 2 4
  arg 3 pick 0 2 4 8
  arg 4 pick 0 2 4 8
func _gleShortFilter3
  arg 0 ptr GI_BUF
  arg 1 ptr GI_BUF
  arg 2 pick 0 1 2 4
  arg 3 pick 0 2 4 8
  arg 4 pick 0 2 4 8
  arg 5 pick 0 2 4 8
func _gleUpdateClipPlane
  arg 0 ptr EX_CTXBa
  arg 1 pick 0
  arg 2 pick 0
  arg 3 pick 0
func _glGetCombinerOutputParameterfvNV_Exec_body
  arg 0 ptr EX_CTXAa
  arg 1 pick 0 0x8591 0x8592 0x8593 1 2
  arg 2 pick 0 0x8594 0x8595 0x1904
  arg 3 pick 0 0x8596 0x8597 0x8598
  arg 4 ptr GI_BUF
func _glGetCombinerOutputParameterfvNV_Exec_body
  arg 0 ptr EX_CTXBa
  arg 1 pick 0 0x8591 0x8592 0x8593 1 2
  arg 2 pick 0 0x8594 0x8595 0x1904
  arg 3 pick 0 0x8596 0x8597 0x8598
  arg 4 ptr GI_BUF
func _gleCheckTexSubImageRange
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_BUF
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 3 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 4 pick 0 1 2 3 4 8 0x10 0xffffffff
func _gleCheckTexSubImageRange
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_BUF
  arg 2 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 3 pick 0 1 2 3 4 8 0x10 0xffffffff
  arg 4 pick 0 1 2 3 4 8 0x10 0xffffffff
func _gleMultiVtxTextureCoordGenNormalST
  arg 0 pick 0
  arg 1 ptr GI_VERT
  arg 2 pick 0 1 2 3 4 5
  arg 3 pick 0 1 2 3
func _gleModifyPixelR
  arg 0 ptr EX_CTXAa
  arg 1 ptr GI_BUF
func _gleModifyPixelR
  arg 0 ptr EX_CTXBa
  arg 1 ptr GI_BUF

type RF0__gleUpdateClipPlan 0x5600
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
pick 0x4188 0 1 3 0x3f 0x21 0x10
  u8 0x4e18 0 1
func _gleUpdateClipPlane
  arg 0 ptr RF0__gleUpdateClipPlan
  arg 1 pick 0
  arg 2 pick 0
  arg 3 pick 0
