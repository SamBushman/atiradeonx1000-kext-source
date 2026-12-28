# AUTO spec (fork G, Dec 28 gen_auto.py): types derived from a linear dataflow scan of the stock disassembly of call-free GLEngine internal functions. RUN WITH FNFUZZ_FLOATARGS=1. Floats via randfill (<2.0), int/byte/half fields loaded by the function get small flag-like values, pointer fields point to child types.
type A0_2 0x400
  randfill 0 0x400 0x40000000
type A0_3 0x400
  randfill 0 0x400 0x40000000
type A0_4 0x400
  randfill 0 0x400 0x40000000
type A0_5 0x400
  randfill 0 0x400 0x40000000
type A0_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x325c A0_2
  ptr 0x3260 A0_3
  ptr 0x3264 A0_4
  ptr 0x3268 A0_5
  pick 0x3288 0 1 2 3 4 8 0x10 0x1701
  pick 0x328c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3290 0 1 2 3 4 8 0x10 0x1701
  pick 0x3294 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A0_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelRGBA
  arg 0 ptr A0_0
  arg 1 ptr A0_1
type A1_2 0x400
  randfill 0 0x400 0x40000000
type A1_3 0x400
  randfill 0 0x400 0x40000000
type A1_4 0x400
  randfill 0 0x400 0x40000000
type A1_5 0x400
  randfill 0 0x400 0x40000000
type A1_6 0x400
  randfill 0 0x400 0x40000000
type A1_0 0x32a0
  randfill 0 0x32a0 0x40000000
  pick 0x3210 0 1 2 3 4 8 0x10 0x1701
  pick 0x3214 0 1 2 3 4 8 0x10 0x1701
  ptr 0x324c A1_3
  ptr 0x3250 A1_4
  ptr 0x3254 A1_5
  ptr 0x3258 A1_6
  pick 0x3278 0 1 2 3 4 8 0x10 0x1701
  pick 0x327c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3280 0 1 2 3 4 8 0x10 0x1701
  pick 0x3284 0 1 2 3 4 8 0x10 0x1701
type A1_1 0x40
  randfill 0 0x40 0x40000000
  pick 0x18 0 1 2 3 4 8 0x10 0x1701
  pick 0x1c 0 1 2 3 4 8 0x10 0x1701
func _gleModifyPixelRGBAIndex
  arg 0 ptr A1_0
  arg 1 ptr A1_1
type A2_0 0x3240
  randfill 0 0x3240 0x40000000
type A2_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelHILO
  arg 0 ptr A2_0
  arg 1 ptr A2_1
type A3_0 0x3260
  randfill 0 0x3260 0x40000000
type A3_1 0x50
  randfill 0 0x50 0x40000000
func _gleModifyPixelDSDTMagVib
  arg 0 ptr A3_0
  arg 1 ptr A3_1
type A4_2 0x400
  randfill 0 0x400 0x40000000
type A4_3 0x400
  randfill 0 0x400 0x40000000
type A4_4 0x400
  randfill 0 0x400 0x40000000
type A4_5 0x400
  randfill 0 0x400 0x40000000
type A4_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x325c A4_2
  ptr 0x3260 A4_3
  ptr 0x3264 A4_4
  ptr 0x3268 A4_5
  pick 0x3288 0 1 2 3 4 8 0x10 0x1701
  pick 0x328c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3290 0 1 2 3 4 8 0x10 0x1701
  pick 0x3294 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A4_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelSignedRGBA
  arg 0 ptr A4_0
  arg 1 ptr A4_1
type A5_2 0x400
  randfill 0 0x400 0x40000000
type A5_3 0x400
  randfill 0 0x400 0x40000000
type A5_4 0x400
  randfill 0 0x400 0x40000000
type A5_5 0x400
  randfill 0 0x400 0x40000000
type A5_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x325c A5_2
  ptr 0x3260 A5_3
  ptr 0x3264 A5_4
  ptr 0x3268 A5_5
  pick 0x3288 0 1 2 3 4 8 0x10 0x1701
  pick 0x328c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3290 0 1 2 3 4 8 0x10 0x1701
  pick 0x3294 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A5_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelSignedRGB_UnsignedA
  arg 0 ptr A5_0
  arg 1 ptr A5_1
type A6_0 0x40
  randfill 0 0x40 0x40000000
type A6_1 0x40
  randfill 0 0x40 0x40000000
func _gleInsertPixel_RGBA_Int
  arg 0 ptr A6_0
  arg 1 ptr A6_1
type A7_0 0x40
  randfill 0 0x40 0x40000000
type A7_1 0x40
  randfill 0 0x40 0x40000000
func _gleInsertPixel_ABGR_EXT_Int
  arg 0 ptr A7_0
  arg 1 ptr A7_1
type A8_0 0x40
  randfill 0 0x40 0x40000000
type A8_1 0x40
  randfill 0 0x40 0x40000000
func _gleInsertPixel_BGRA_EXT_Int
  arg 0 ptr A8_0
  arg 1 ptr A8_1
type A9_0 0x40
  randfill 0 0x40 0x40000000
type A9_1 0x40
  randfill 0 0x40 0x40000000
func _gleInsertPixel_BGR_EXT_Int
  arg 0 ptr A9_0
  arg 1 ptr A9_1
type A10_0 0x40
  randfill 0 0x40 0x40000000
type A10_1 0x40
  randfill 0 0x40 0x40000000
func _gleInsertPixel_RGB_Int
  arg 0 ptr A10_0
  arg 1 ptr A10_1
type A11_0 0x400
  randfill 0 0x400 0x40000000
func _glePolyArea
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A11_0
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
type A12_1 0x40
  randfill 0 0x40 0x40000000
type A12_2 0x40
  randfill 0 0x40 0x40000000
type A12_0 0x400
  randfill 0 0x400 0x40000000
  ptr 0x0 A12_1
  ptr 0x4 A12_2
func _glePolyAreaPtr
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A12_0
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
type A13_0 0x5000
  randfill 0 0x5000 0x40000000
  u8 0x4fe1 0 3
  u8 0x4fe3 0 3
type A13_1 0x40
  randfill 0 0x40 0x40000000
type A13_2 0x40
  randfill 0 0x40 0x40000000
type A13_3 0x40
  randfill 0 0x40 0x40000000
type A13_4 0x40
  randfill 0 0x40 0x40000000
func _gleCullTriangle
  arg 0 ptr A13_0
  arg 1 ptr A13_1
  arg 2 ptr A13_2
  arg 3 ptr A13_3
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A13_4
type A14_0 0x5000
  randfill 0 0x5000 0x40000000
  u8 0x4fe1 0 3
  u8 0x4fe3 0 3
type A14_1 0x40
  randfill 0 0x40 0x40000000
type A14_2 0x40
  randfill 0 0x40 0x40000000
type A14_3 0x40
  randfill 0 0x40 0x40000000
type A14_4 0x40
  randfill 0 0x40 0x40000000
type A14_5 0x40
  randfill 0 0x40 0x40000000
func _gleCullQuad
  arg 0 ptr A14_0
  arg 1 ptr A14_1
  arg 2 ptr A14_2
  arg 3 ptr A14_3
  arg 4 ptr A14_4
  arg 5 ptr A14_5
type A15_0 0x3d30
  randfill 0 0x3d30 0x40000000
type A15_1 0x400
  randfill 0 0x400 0x40000000
func _gleVtxTextureCoordGenEyeST
  arg 0 ptr A15_0
  arg 1 ptr A15_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
type A16_0 0x3d40
  randfill 0 0x3d40 0x40000000
type A16_1 0x400
  randfill 0 0x400 0x40000000
func _gleVtxTextureCoordGenObjectST
  arg 0 ptr A16_0
  arg 1 ptr A16_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
type A17_0 0x3d30
  randfill 0 0x3d30 0x40000000
type A17_1 0x400
  randfill 0 0x400 0x40000000
func _gleMultiVtxTextureCoordGenEyeST
  arg 0 ptr A17_0
  arg 1 ptr A17_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
type A18_0 0x3d40
  randfill 0 0x3d40 0x40000000
type A18_1 0x400
  randfill 0 0x400 0x40000000
func _gleMultiVtxTextureCoordGenObjectST
  arg 0 ptr A18_0
  arg 1 ptr A18_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
type A19_0 0x400
  randfill 0 0x400 0x40000000
type A19_1 0x400
  randfill 0 0x400 0x40000000
  u8 0x0 0 3
func _gleByteFilter2
  arg 0 ptr A19_0
  arg 1 ptr A19_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
type A20_0 0x400
  randfill 0 0x400 0x40000000
type A20_1 0x400
  randfill 0 0x400 0x40000000
func _gleShortFilter1
  arg 0 ptr A20_0
  arg 1 ptr A20_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
type A21_0 0x400
  randfill 0 0x400 0x40000000
type A21_1 0x400
  randfill 0 0x400 0x40000000
func _gleFloatFilter1
  arg 0 ptr A21_0
  arg 1 ptr A21_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
type A22_0 0x400
  randfill 0 0x400 0x40000000
type A22_1 0x400
  randfill 0 0x400 0x40000000
func _gleFloatFilter2
  arg 0 ptr A22_0
  arg 1 ptr A22_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
type A23_0 0x40
  randfill 0 0x40 0x40000000
func _gleCreateGlobalLevel
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A23_0
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
