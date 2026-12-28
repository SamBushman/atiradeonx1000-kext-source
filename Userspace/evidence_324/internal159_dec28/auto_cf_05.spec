# AUTO spec (fork G, Dec 28 gen_auto.py): types derived from a linear dataflow scan of the stock disassembly of call-free GLEngine internal functions. RUN WITH FNFUZZ_FLOATARGS=1. Floats via randfill (<2.0), int/byte/half fields loaded by the function get small flag-like values, pointer fields point to child types.
type A0_0 0x50
  randfill 0 0x50 0x40000000
  u16 0x34 0 3
func _gleTextureTargetExtractor
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A0_0
type A1_2 0x400
  randfill 0 0x400 0x40000000
type A1_0 0x4e00
  randfill 0 0x4e00 0x40000000
  ptr 0x4858 A1_2
  u16 0x487c 0 3
  pick 0x4de4 0 1 2 3 4 8 0x10 0x1701
type A1_1 0x400
  randfill 0 0x400 0x40000000
func _gleSubmitVertexCopy
  arg 0 ptr A1_0
  arg 1 ptr A1_1
