# AUTO spec (fork G, Dec 28 gen_auto.py): types derived from a linear dataflow scan of the stock disassembly of call-free GLEngine internal functions. RUN WITH FNFUZZ_FLOATARGS=1. Floats via randfill (<2.0), int/byte/half fields loaded by the function get small flag-like values, pointer fields point to child types.
type A0_0 0x400
  randfill 0 0x400 0x40000000
type A0_1 0x400
  randfill 0 0x400 0x40000000
func _gleMap1ColordLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A0_0
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 ptr A0_1
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
type A1_0 0x400
  randfill 0 0x400 0x40000000
type A1_1 0x400
  randfill 0 0x400 0x40000000
func _gleMap1VertexAttrib4dLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A1_0
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 ptr A1_1
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
type A2_0 0x400
  randfill 0 0x400 0x40000000
type A2_1 0x400
  randfill 0 0x400 0x40000000
type A2_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Vertex3fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A2_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A2_1
  arg 6 ptr A2_2
type A3_0 0x400
  randfill 0 0x400 0x40000000
type A3_1 0x400
  randfill 0 0x400 0x40000000
type A3_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Vertex4fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A3_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A3_1
  arg 6 ptr A3_2
type A4_0 0x400
  randfill 0 0x400 0x40000000
type A4_1 0x400
  randfill 0 0x400 0x40000000
type A4_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1ColorfLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A4_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A4_1
  arg 6 ptr A4_2
type A5_0 0x400
  randfill 0 0x400 0x40000000
type A5_1 0x40
  randfill 0 0x40 0x40000000
func _gleMap1IndexfLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A5_0
  arg 6 ptr A5_1
type A6_0 0x400
  randfill 0 0x400 0x40000000
type A6_1 0x400
  randfill 0 0x400 0x40000000
type A6_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1NormalfLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A6_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A6_1
  arg 6 ptr A6_2
type A7_0 0x400
  randfill 0 0x400 0x40000000
type A7_1 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Texture1fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A7_0
  arg 6 ptr A7_1
type A8_0 0x400
  randfill 0 0x400 0x40000000
type A8_1 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Texture2fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A8_0
  arg 6 ptr A8_1
type A9_0 0x400
  randfill 0 0x400 0x40000000
type A9_1 0x400
  randfill 0 0x400 0x40000000
type A9_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Texture3fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A9_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A9_1
  arg 6 ptr A9_2
type A10_0 0x400
  randfill 0 0x400 0x40000000
type A10_1 0x400
  randfill 0 0x400 0x40000000
type A10_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1Texture4fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A10_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A10_1
  arg 6 ptr A10_2
type A11_0 0x400
  randfill 0 0x400 0x40000000
type A11_1 0x40
  randfill 0 0x40 0x40000000
func _gleMap1VertexAttrib1fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A11_0
  arg 6 ptr A11_1
type A12_0 0x400
  randfill 0 0x400 0x40000000
type A12_1 0x40
  randfill 0 0x40 0x40000000
func _gleMap1VertexAttrib2fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A12_0
  arg 6 ptr A12_1
type A13_0 0x400
  randfill 0 0x400 0x40000000
type A13_1 0x400
  randfill 0 0x400 0x40000000
type A13_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1VertexAttrib3fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A13_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A13_1
  arg 6 ptr A13_2
type A14_0 0x400
  randfill 0 0x400 0x40000000
type A14_1 0x400
  randfill 0 0x400 0x40000000
type A14_2 0x40
  randfill 0 0x40 0x40000000
func _gleMap1VertexAttrib4fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A14_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 ptr A14_1
  arg 6 ptr A14_2
type A15_0 0x400
  randfill 0 0x400 0x40000000
func _gleMap2VertexAttrib4fLoad
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A15_0
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 10 pick 0 1 2 3 4 8 0x1700 0x1701
func _gleGetFrac
type A17_2 0x400
  randfill 0 0x400 0x40000000
type A17_3 0x400
  randfill 0 0x400 0x40000000
  pick 0x-4 0 1 2 3 4 8 0x10 0x1701
type A17_0 0x3430
  randfill 0 0x3430 0x40000000
  pick 0x3210 0 1 2 3 4 8 0x10 0x1701
  pick 0x3214 0 1 2 3 4 8 0x10 0x1701
  ptr 0x326c A17_3
  pick 0x3274 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A17_1 0x40
  randfill 0 0x40 0x40000000
  pick 0x18 0 1 2 3 4 8 0x10 0x1701
  pick 0x1c 0 1 2 3 4 8 0x10 0x1701
func _gleModifyPixelStencil
  arg 0 ptr A17_0
  arg 1 ptr A17_1
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 8 0x1700 0x1701
type A18_0 0x3220
  randfill 0 0x3220 0x40000000
type A18_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelDepth
  arg 0 ptr A18_0
  arg 1 ptr A18_1
type A19_2 0x400
  randfill 0 0x400 0x40000000
type A19_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x325c A19_2
  pick 0x3288 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A19_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelR
  arg 0 ptr A19_0
  arg 1 ptr A19_1
type A20_2 0x400
  randfill 0 0x400 0x40000000
type A20_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x3260 A20_2
  pick 0x328c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A20_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelG
  arg 0 ptr A20_0
  arg 1 ptr A20_1
type A21_2 0x400
  randfill 0 0x400 0x40000000
type A21_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x3264 A21_2
  pick 0x3290 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A21_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelB
  arg 0 ptr A21_0
  arg 1 ptr A21_1
type A22_2 0x400
  randfill 0 0x400 0x40000000
type A22_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x3268 A22_2
  pick 0x3294 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A22_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelA
  arg 0 ptr A22_0
  arg 1 ptr A22_1
type A23_2 0x400
  randfill 0 0x400 0x40000000
type A23_3 0x400
  randfill 0 0x400 0x40000000
type A23_4 0x400
  randfill 0 0x400 0x40000000
type A23_0 0x3430
  randfill 0 0x3430 0x40000000
  ptr 0x325c A23_2
  ptr 0x3260 A23_3
  ptr 0x3264 A23_4
  pick 0x3288 0 1 2 3 4 8 0x10 0x1701
  pick 0x328c 0 1 2 3 4 8 0x10 0x1701
  pick 0x3290 0 1 2 3 4 8 0x10 0x1701
  pick 0x3414 0 1 2 3 4 8 0x10 0x1701
type A23_1 0x40
  randfill 0 0x40 0x40000000
func _gleModifyPixelRGB
  arg 0 ptr A23_0
  arg 1 ptr A23_1
