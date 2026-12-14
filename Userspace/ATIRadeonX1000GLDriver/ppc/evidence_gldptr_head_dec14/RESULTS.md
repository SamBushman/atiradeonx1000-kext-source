# GLDriver gldptr / gld_rz DIFF rows - head image gld_f7ee837f (Dec 14)

Image labels: **h** = head `gld_f7ee837f` (md5 bb5744bd...), **r** = `gld_r3parity` (e949dab5..., the image the first gldptr runs used), **s** = stock-copy control (stock dylib copy as the "rebuilt" side, offsets = stock offsets).
All rows: 150 trials plain / 50 NaN, `FNFUZZ_ALARM_US=30000000`, files `out_{rz,ctx,imp,gldrz}_{h,r,s}_{plain,nan}.full`, ledgers `sub_*.tsv`.
Nothing here is a pass. "control-limited" = the stock-copy control differs too, so the test cannot see a rebuilt defect on that row.

| row (ledger) | h plain/nan | s plain/nan | classification |
|---|---|---|---|
| gld_fillCapsBlock (rz) | 122 / 34 | 0 / 0 | deliberate, documented: one byte (+0x12e = bit 15 of caps word 2, 0x74fc->0xf4fc), 156/156 differing trials, residual 0 (`Tests/evidence/ogl2_srgb_trace_dec08.md` l.28, commit 8e0decb2, #16) |
| gld_updateTextureUnitState (rz) | 4 / 1 | 0 / 0 | deliberate NPOT: only word bits 8-11 of the unit word at ctx+0x240+8i+0x18ac. Stock `rlwimi` (0xa80f4-0xa8100) only inserts bits 0x70 and 0x00f80000 and keeps bits 8-11; rebuilt masks `0xff07f08f` (clears bits 8-11) and ORs `gld_npotRepeatMask<<8` (`Tests/evidence/ogl2_npot_dec08.md`, commit 726cf2dc) |
| gldValidatePointSize (rz) | 16 / 4 | 0 / 0 | deliberate #132 clamp: differing bytes only ctx+0x1ccc..0x1ccf |
| gld_texelBytes (rz NaN) | 0 / 1 | 0 / 0 | identical code; formatIndex 0xff reads `textureFormatTable` past its end; data there differs between images. Valid values: setters in part_005.c store literals <= 0x29 and `window_mode_to_ati_format` returns <= 0x2c; whole-corpus stores to texture+0x38 not audited; real table size not established |
| gld_createInternalTexture (ctx / imp) | 3 / 1 | 0 / 0 | both directions (trial 41 stock creates, 74 and 101 rebuilt creates). malloc sizes DIFFER: trial 41 stock 188743500, rebuilt 0xcfffd300 (= stock x 64); trials 74, 101 differ too. formatIndex (r8&0xff) = 0xff in all three: same table-past-the-end read as gld_texelBytes (`1<<(table[0xff].field14&7)`), the sole caller (part_015.c:2556) passes 1. Not an environment effect |
| gld_makeTextureResidentOrDelete (rz) | 1 / 0 | 0 / 0 | NOT ESTABLISHED: one byte at texture+0x58 (0x80 vs 0xb4); callee gldTextureMakeResident (8252 bytes) is not in the gldptr ledgers |
| arbfpFetchParameterValue, gld_updateInverseMatrix | - | - | G: dead r3 / dead f1 (EVIDENCE_324_final_f7ee837f_gate.md, 05ab9d0b) |
| gld_emitDirtyStatePackets, ConstRecord__insertSwizzleVariants, Inst__foldChainedDest_001494dc, PackState__placeSourcesRecursive, Scheduler__assignFreshVirtualRegister, ConstantSlots__{tryAddToRow,tryAssignSourceToBothHalves,tryAssignPair,tryAssignSingle}, R300SchedModel__vslot12, R300VSchedModel__vslot17 (ctx) | 11 rows differ | 11 rows differ, same rate | control-limited: address-dependent, cause not established |
| gld_updateSampleCoverage (rz, id 297) | 10 / 4 | 10 / 4 | control-limited: wild table index `samplePatternTable + (count-1)*4`, count from `*(*(ctx+4)+0x2a50)`; stock reads a mapped page, rebuilt and stock-copy fault (st 11) on that read: result depends on where the image is loaded |
| gldTextureFormatLookup, gld_getTextureFormatInfo, R300VMachineAssembler__transitionState (rz) | 5, 2, 5 | 5, 1, 1 | control-limited (partly for the last two) |
| Program__interpSlotOfIlType, Program__laneKindOfIlType, Program__laneKindOfInterpSlot, Table__interpolatorKindToCode, RegKind__vectorWidthKind, RegKind__laneSourceCount, RegKind__flagBit0/6/7/8, Table1ea904__hasFlag0x11 (gld_rz) | 11/6/15/8/20/16/6/9/22/18/11 plain | 10/2/8/5/5/4/2/2/3/5/3 plain | single-table lookups with an unbounded integer index (e.g. `RegKind__flagBit7` = `regKindInfo_flagsWord[regKind*0x10]>>7&1`, stock 0x126708 identical). Control differs too but less: partly control-limited; the rebuilt data beyond the table differs from stock. Not shown whether real callers bound the index |
| psnProgramToDecoded, psnDumpPixelShader (gld_rz) | 1, 4 | 0, 0 | not established; psnDumpPixelShader first flip was stock st=10 vs rebuilt 0 |
| scDumpPixelProgramPsn (gld_rz) | 0 | 0 | not reproduced (G's 12-trial run: "REBUILT READS UNINITIALISED STACK") |
| _gldDestroyFence, _gldDestroyFramebuffer, arbEmitRecord1Src_op47, IRInst__unlinkAndClearFlag0, BitSet__setBit42c, R300VMachineAssembler__vslot43_beginLoop, R520MachineAssembler__setRsTexCoordFields, IRInst__scaleByOutputScale | 0 | - | not reproduced on rerun (single-trial status flips in both directions, original run on r3parity); not established |

The first gldptr counts (rz 14/9 differ, ctx 15/9, imp 0/1) were produced on `gld_r3parity`, not on head.
