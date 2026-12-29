# parent-level spec for gld_decodeProgramOperandOffset (fork G Dec 28): r3 picks chosen by unicorn coverage search over the stock image so every true-extent block (0x96b0..0x9b6c) is dispatched; r4 unused, r5/r6 out words. [v2 Dec 28: 64 r3 picks (the parser cap), 63 true-extent blocks have >=2 picks, 4 have 1; v1 had 1 pick for block 0x9908 and native 200 trials never sampled it. Run >=600 trials]
type DPO_OUT 0x10
  randfill 0 0x10 0x40000000
type DPO_FLAG 0x10
  randfill 0 0x10 0x40000000
func gld_decodeProgramOperandOffset
  arg 0 pick 0x47f019c8 0xa0b0312f 0xd328147f 0xc447c863 0x8bc7aa60 0xd6a8257f 0x5224898c 0x91040895 0x7c272d02 0xf5d0616d 0x70004 0x561086b4 0x8a280200 0x33e8e812 0x1062dc83 0x116bc184 0xfd08a935 0x4f233370 0xeb036197 0x4690f238 0x2ca58505 0xde50cf88 0x45a538a8 0xeb85fc96 0x74ea03a1 0x1ce5319a 0x63e55752 0xd244527e 0x1e4d9d30 0x5b05d794 0xa30e0273 0xed83c206 0x4ba40c91 0x1b8cc978 0x502382ac 0xea5bd7b 0xfcc4b40f 0xf84ea598 0x33486353 0xb9cb0ee9 0x274c3813 0x5d63e6f2 0x1a643392 0xea265205 0xcce3d627 0xd2633535 0x80261357 0x9bc54582 0xfe2334ac 0xd6ad94e7 0x38854d01 0x1d25e6a8 0xa8636013 0x5303939b 0xb6c5d236 0xd068da46 0x1627ee41 0x20aa47b7 0x6b830575 0x84a5a1c0 0x63277046 0x7231417 0x2ea78d2c 0xf87af31
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr DPO_OUT
  arg 3 ptr DPO_FLAG
# AUTO spec (fork G, Dec 28 gen_auto.py): types derived from a linear dataflow scan of the stock disassembly of call-free GLDriver leaf functions. RUN WITH FNFUZZ_FLOATARGS=1. Floats via randfill (<2.0), int/byte/half fields loaded by the function get small flag-like values, pointer fields point to child types.
func gldDepthBitsToFormatMask
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func gldColorBitsToFormatMask
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func gldAlphaBitsToFormatMask
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A3_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_0000973c
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A3_0
func gld_decodeProgramOperandOffset_frag_00009750
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
type A5_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_0000979c
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A5_0
type A6_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097ac
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A6_0
type A7_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097bc
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A7_0
type A8_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097cc
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A8_0
type A9_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097dc
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A9_0
type A10_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097ec
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A10_0
type A11_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000097fc
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A11_0
type A12_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_00009810
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A12_0
func gld_decodeProgramOperandOffset_frag_00009880
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
type A14_0 0x40
  randfill 0 0x40 0x40000000
func gld_decodeProgramOperandOffset_frag_000098c8
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A14_0
func gldFormatAlphaBits
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func gldPixelUnitBytes
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
type A17_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
type A17_1 0x40
  randfill 0 0x40 0x40000000
  pick 0x8 0 1 2 3 4 8 0x10 0x1701
  pick 0x18 0 1 2 3 4 8 0x10 0x1701
  u16 0x24 0 3
  u16 0x26 0 3
  pick 0x28 0 1 2 3 4 8 0x10 0x1701
func gld_encodePixelFormatFlags
  arg 0 ptr A17_0
  arg 1 ptr A17_1
type A18_0 0x40
  randfill 0 0x40 0x40000000
func dxt1DecodeColorIndex
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A18_0
func floatToHalfBits
func copyIndices16Swapped_prefetch_entry
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func copyIndices16Swapped_dcbz_entry
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func glReadPixels_entry
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 8 0x1700 0x1701
type A23_0 0x400
  randfill 0 0x400 0x40000000
func gld_emitRenderTargetPacket
  arg 0 ptr A23_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
type A24_5 0x400
  randfill 0 0x400 0x40000000
type A24_4 0x40
  randfill 0 0x40 0x40000000
  pick 0x10 0 1 2 3 4 8 0x10 0x1701
type A24_0 0x40
  randfill 0 0x40 0x40000000
  ptr 0x0 A24_4
  pick 0x10 0 1 2 3 4 8 0x10 0x1701
type A24_1 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
  u16 0x6 0 3
type A24_2 0x40
  randfill 0 0x40 0x40000000
type A24_3 0x40
  randfill 0 0x40 0x40000000
func fpilBuildDestinationToken
  arg 0 ptr A24_0
  arg 1 ptr A24_1
  arg 2 ptr A24_2
  arg 3 ptr A24_3
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
type A25_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func fpilSetComponentSelect
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 ptr A25_0
type A26_4 0x40
  randfill 0 0x40 0x40000000
  pick 0x10 0 1 2 3 4 8 0x10 0x1701
type A26_0 0x40
  randfill 0 0x40 0x40000000
  ptr 0x0 A26_4
  pick 0x14 0 1 2 3 4 8 0x10 0x1701
type A26_1 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
type A26_2 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
type A26_3 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func fpilTranslateDestination
  arg 0 ptr A26_0
  arg 1 ptr A26_1
  arg 2 ptr A26_2
  arg 3 ptr A26_3
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
func fragmentTranslateScalarMath
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func floatToFp24
func fp24ToFloat
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A30_0 0x2960
  randfill 0 0x2960 0x40000000
  pick 0x44 0 1 2 3 4 8 0x10 0x1701
  u8 0x1136 0 3
  u8 0x11d0 0 3
  pick 0x1e5c 0 1 2 3 4 8 0x10 0x1701
  pick 0x1e70 0 1 2 3 4 8 0x10 0x1701
  pick 0x294c 0 1 2 3 4 8 0x10 0x1701
func gldReselectProgramStream
  arg 0 ptr A30_0
type A31_2 0x3190
  randfill 0 0x3190 0x40000000
  pick 0x3170 0 1 2 3 4 8 0x10 0x1701
  u16 0x3172 0 3
type A31_1 0x40
  randfill 0 0x40 0x40000000
  ptr 0x10 A31_2
type A31_0 0x1b50
  randfill 0 0x1b50 0x40000000
  ptr 0x4 A31_1
  pick 0x1b3c 0 1 2 3 4 8 0x10 0x1701
func gldValidatePolygonMode
  arg 0 ptr A31_0
func recordGetWriteEnable
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
type A33_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func recordSetWriteMask
  arg 0 ptr A33_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
func recordGetSourceSelect
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
type A35_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func recordSetSourceSelect
  arg 0 ptr A35_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func noop_914c0
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpEmitSphereMapCoordChecked
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpPrepareRescaledNormal
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpEmitInverseEyeDistance_955a0
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpEmitEyeVector_955c0
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpEmitEyePosition
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func ffvpPrepareEyeNormal
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A43_2 0x2e20
  randfill 0 0x2e20 0x40000000
  u16 0x2e04 0 3
  u16 0x2e06 0 3
  u16 0x2e08 0 3
type A43_1 0x40
  randfill 0 0x40 0x40000000
  ptr 0x10 A43_2
type A43_0 0x1890
  randfill 0 0x1890 0x40000000
  ptr 0x4 A43_1
  pick 0x44 0 1 2 3 4 8 0x10 0x1701
  u8 0x121 0 3
  pick 0x1874 0 1 2 3 4 8 0x10 0x1701
  pick 0x1878 0 1 2 3 4 8 0x10 0x1701
func ffvpBuildFogKey
  arg 0 ptr A43_0
func gldValidateVertexProgramState
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func gld_getShaderTexUnitMask
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func gld_getFragmentShaderKind
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A47_0 0x40
  randfill 0 0x40 0x40000000
type A47_1 0x40
  randfill 0 0x40 0x40000000
func gld_convertDestOperand
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 ptr A47_0
  arg 4 ptr A47_1
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
func gld_classifyOperand
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 8 0x1700 0x1701
func psnMaskIsSingleComponent
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A50_0 0x40
  randfill 0 0x40 0x40000000
  u16 0x4 0 3
  u16 0x6 0 3
func psnDecDestMatchesRegMask
  arg 0 ptr A50_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func ConstBank__addMappedEntry
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 8 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 9 pick 0 1 2 3 4 8 0x1700 0x1701
func Compiler__logf
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 8 0x1700 0x1701
func noop_e138c
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A54_2 0xb0
  randfill 0 0xb0 0x40000000
  pick 0x94 0 1 2 3 4 8 0x10 0x1701
type A54_1 0x40
  randfill 0 0x40 0x40000000
  ptr 0x0 A54_2
type A54_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
  ptr 0x20 A54_1
func EncoderState__emitInstruction
  arg 0 ptr A54_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
type A55_0 0x400
  randfill 0 0x400 0x40000000
  u8 0x1c 0 3
type A55_1 0x400
  randfill 0 0x400 0x40000000
func OpcodeRecord__getOperandByteB
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A55_0
  arg 2 ptr A55_1
func SelectWord__areCompatible
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
type A57_0 0x400
  randfill 0 0x400 0x40000000
  u8 0x1c 0 3
type A57_1 0x400
  randfill 0 0x400 0x40000000
func OpcodeRecord__getOperandByte
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A57_0
  arg 2 ptr A57_1
type A58_0 0x180
  randfill 0 0x180 0x40000000
  pick 0x160 0 1 2 3 4 8 0x10 0x1701
type A58_1 0x490
  randfill 0 0x490 0x40000000
  pick 0x478 0 1 2 3 4 8 0x10 0x1701
func IRInst__hasNoUses
  arg 0 ptr A58_0
  arg 1 ptr A58_1
type A59_2 0x160
  randfill 0 0x160 0x40000000
  pick 0x140 0 1 2 3 4 8 0x10 0x1701
type A59_3 0x160
  randfill 0 0x160 0x40000000
  pick 0x140 0 1 2 3 4 8 0x10 0x1701
type A59_0 0x40
  randfill 0 0x40 0x40000000
  ptr 0x0 A59_2
type A59_1 0x40
  randfill 0 0x40 0x40000000
  ptr 0x0 A59_3
func Compare__descendingByField140
  arg 0 ptr A59_0
  arg 1 ptr A59_1
func Value__lowHalfword
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
type A61_1 0x400
  randfill 0 0x400 0x40000000
type A61_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func ExprRecordTable__hashByExpr
  arg 0 ptr A61_0
type A62_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func PtrSet__hashPtr
  arg 0 ptr A62_0
type A63_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
func KhanPs__vslot66_callHelper189788
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 1 ptr A63_0
type A64_0 0x70
  randfill 0 0x70 0x40000000
  pick 0x5c 0 1 2 3 4 8 0x10 0x1701
func R300MachineAssembler__vslot65_declareNodeRegisters
  arg 0 ptr A64_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
type A65_0 0x40
  randfill 0 0x40 0x40000000
  pick 0x0 0 1 2 3 4 8 0x10 0x1701
  u16 0x2 0 3
func ilInstructionHeaderWordCount
  arg 0 ptr A65_0
type A66_0 0xc0
  randfill 0 0xc0 0x40000000
  pick 0xac 0 1 2 3 4 8 0x10 0x1701
func R520MachineAssembler__vslot65_declareNodeRegisters
  arg 0 ptr A66_0
  arg 1 pick 0 1 2 3 4 8 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef14
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef22
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef24
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef25
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef26
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef27
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _savef28
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
func _restf14
  arg 0 pick 0 1 2 3 4 8 0x1700 0x1701
