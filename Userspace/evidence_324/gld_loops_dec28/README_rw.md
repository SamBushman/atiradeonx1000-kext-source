# GLDriver loop leftovers, group RW (full coverage, only the rot partner was weak) — G, Dec 28 22:50, emulator-predicted
8 rows, one 2-row ledger each (target + one partner, partner = next row, run with the target's args), spec auto_gld_loops_v3.spec 9e37a0882d27692520bda87749836e5a (func blocks for each target), blocks_rw.tsv 40213716ca61d43835dbd85b71de7986, head GLDriver 20782dd9, FLOATARGS PROFILE_GRAPH (no ARENA_KB change), >=300 trials, equal-tag repeats. All typed i (exact2 i). Partners are already VERIFIED-DIFFERENTIAL rows (credit only the target).
Emulator (specdev 300 trials): every pair EMU-CREDITABLE, full blocks, 0 diffs, rot DT 300, rot both-normal 300.
| target | partner | ledger md5 | blocks |
| dxt5EncodeAlphaBlock | psnPackedLaneComponent | e724e06eab8e75c1398e52b6a66c1935 | 21/21 |
| gld_roundUpToPowerOfTwo | psnPackedLaneComponent | f2c8d8f5245b803076835249fc2e9f22 | 5/5 |
| psnDecAlphaComponentReadsReg | psnPackedLaneSource | 35a046a5c6052a431640ceb17051eab2 | 9/9 |
| psnDecReadsRegMask | psnPackedLaneSource | 0d9835eb0670e4f123466f17994fca82 | 9/9 |
| ilAllocLowestFreeBit8 | psnPackedLaneComponent | ed0feb3f5062f6a00a3bfdd9856f93f4 | 4/4 |
| BitSet256__findNthSetBit | SelectWord__isSplat | 9395727a6eb4f98ae4650bd6dd229c84 | 10/10 |
| BitSet__findFirstSet | psnPackedLaneComponent | 026677a07da8db696938fd2a1b56b2a5 | 9/9 |
| PackState__reset | psnPackedLaneComponent | ff515995530e27a932aa98747d8d0d00 | 3/3 |
Caveat: the emulator has no harness guard; spec uses `pick`/`ptr` only (no fn/fnd slots), so the native-guard trap of j458 does not apply. Several targets take ints only; a pointer-typed partner arg is the target's arg value (run with target's args).

## Group RW2 (Dec 28 23:15): rows whose coverage gaps were spec value choices (spec v4 = v3 + targeted picks), emulator-predicted
Spec auto_gld_loops_v4.spec db587240d3584b7970ea3a4be8469a15 (diff vs v3: A7_1/A10_1 `u8 0x1 0 7` (leader needs low nibble 4); ConstKey A35_0 `u8 0x15c 0 255`; firstWrittenComponent arg picks 0x01010101..; fillUnused arg1 picks 0x04040404..; DestToken Low/High picks (separate High type PT_DestToken__componentWord_H); psnDecSourceHasPartialMask arg1 0..3, arg2 masks, `u16 0x86 0 3`). Blocks blocks_rw2.tsv 6c76e028f4718a6400055c5c64bc4591. Head GLDriver 20782dd9, FLOATARGS PROFILE_GRAPH, >=300 trials.
All 10: EMU-CREDITABLE (300 trials, 0 diffs, same-copy DT 0, full blocks, rot both-normal 300). ret letters from exact2 (all i except SelectWord__fillUnusedWithFirstUsed = v).
Not fixable by spec: BitSet__clearAllWords leader 0x134dd0 is unreachable (`cmplwi r0,1; bge` after `beqlr` on 0: the `li r2,1` block needs 0<r0<1) -> dead block; H true-extent decides.
Remaining gaps (need real struct preconditions, still custom specs): gld_emitQueryBeginPacket, gld_emitUnitObjectPacket, gldTextureFormatCodeMatchesType/FromFormatType, fpilMapConstantRegister, gldValidateVertexStreams, extvsOperandDataType, regBindingSetFixedRegister, psnEncodeHwProgramPhased, psnPlanPhases, psnRaReleaseUse, psnRaAssignDefinition, ilRecordRegisterUse, ConstKey__compareOrdered, ConstantSlots__rowsCompatible, Array__firstIndexOfEntry, gldFlushDataCacheRange(Sync), psnDecSwapAddressSlotsInSources.

## Group RW3 (G5 date Dec 28 ~21:50): BitSet__clearAllWords (dead block 0x134dd0 proven in ../dead_block_dec28)
ledger_rw3_BitSet__clearAllWords.tsv (id 43138 target, partner psnPackedLaneComponent, pc p, ret i), blocks_rw3_clearAllWords.tsv = stock leaders 134db0,134dc0,134dd8,134de4 (5 true-extent minus 134dd0), spec auto_gld_loops_v4.spec (func BitSet__clearAllWords). Emulator: EMU-CREDITABLE, 300 trials, 0 diffs, blocks 4/4, rot DT 300, rot both-normal 300.
