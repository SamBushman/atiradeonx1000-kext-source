# GLDriver gapped loop rows, batch 1 (G, Dec 28 G5 ~22:40), emulator-predicted
Spec auto_gld_gap2_b1.spec (accumulates all fixes; one spec for the batch; env `FLOATARGS PROFILE_GRAPH`, native FNFUZZ_ARENA_KB=256 REQUIRED: regBinding object is 0x31000 bytes). Each row: 2-row ledger [target, partner gldTextureFormatCodeFromFormatType 43110] + blocks file (H true-extent leaders from blocks_gld_loops.tsv). 
- fpilMapConstantRegister (43112, pip): 12/12, rot DT 300, rot both-normal 300
- regBindingSetFixedRegister (43117): ledger pc changed iiii -> piii (arg0 is dereferenced at +0x30b8c/+0x30b9c; the old `i` made every run fault); 8/8, rot DT 209, both-normal 300
- extvsOperandDataType (43114, ip): 20/20, rot DT 128, both-normal 300
All EMU-CREDITABLE (300 trials, 0 diffs, same-copy DT 0). run.sh = emulator driver (usage in the file).

## Batch 2 (G5 ~22:45): ConstKey__compareOrdered, ConstantSlots__rowsCompatible, ilRecordRegisterUse
Spec auto_gld_gap2_b2.spec (b1 spec + new picks; env `FLOATARGS PROFILE_GRAPH ARENA_KB=256`). Ledgers ledger_b2_{ck,rc,il}.tsv (target + partner 43110), blocks_b2_*.tsv. Emulator EMU-CREDITABLE: compareOrdered 21/21 rot-both-normal 300; rowsCompatible 21/21; ilRecordRegisterUse 26/26. Note ilRecordRegisterUse block 0xc8648 is reachable ONLY at signed overflow r3=0x7fffffff (r3+1 wraps negative so `blt` falls through) with r5[4]=0x7fffffff: reachable, not dead; the spec has a dedicated alternative for it (A27_1).

## Batch 3: psnRaReleaseUse (with ONE proven-unreachable block, see ../../dead_block_dec28/README_psnRaReleaseUse.md), psnRaAssignDefinition
Spec auto_gld_gap2_b3.spec (b2 spec + A24_*/A25_* table fixes). ReleaseUse 26/26 (27 minus 0xc5b10), AssignDefinition 15/15; rot both-normal 299/300; ledgers ledger_b3_*.tsv, blocks_b3_*.tsv.

## Batch 4: psnDecSwapAddressSlotsInSources, Array__firstIndexOfEntry, gldFlushDataCacheRange, gldFlushDataCacheRangeSync, gld_emitUnitObjectPacket
Spec auto_gld_gap2_b4.spec (b3 spec + new objects), env `FLOATARGS PROFILE_GRAPH ARENA_KB=256`. Ledger pc changed where the first arg was a dereferenced base: DecSwap piii, ArrayFirst pi, Flush ppi, FlushSync ppi, EmitUnitObj ppip. Partners: 43110 for DecSwap/ArrayFirst, 43142 (PackState__reset, writes memory so the rot digest differs) for the two Flush rows and EmitUnitObj. Emulator EMU-CREDITABLE: DecSwap 14/14, ArrayFirst 7/7, Flush 4/4, FlushSync 4/4, EmitUnitObj 6/6 (300 trials, 0 diffs, rot both-normal 300). Flush rows execute dcbst/dcbf/sync natively; the emulator models them as no-ops, so native credit is the real test.

## Batch 5 (G5 date Dec 28 22:55): gldTextureHasNonPowerOfTwoSize2 / gldTextureHasNonPowerOfTwoSize, native-missed blocks 0x2dda8 / 0x30c08 (j482 19/20)
Cause: block 2dda8 (30c08) is `b` reached only when the first dim after border subtraction is a power of two and the second is not (arm 2dd90/30bf0, selected by r10 = byte0(A7_1+1)&0xf in {0,3}). The old spec set only entry k=0 of the 4 texture-level entries (u16 0x3c 0..3 selects k, so 3/4 of trials read garbage dims) and the border byte 0..3, which leaves r11>0 only when border=0: combined probability ~0.3% per trial, so a native 300-trial run could miss it (the emulator hit it once by luck). Fix: second alternative func (NPT*_B/_C): k=0, border 0, dims 1..8 (pow2 {1,2,4,8} vs non-pow2 {3,5,6,7}), low nibble 0..4. Spec auto_gld_gap2_b5.spec; ledger pc `i` -> `p` (arg0 is a dereferenced pointer). Emulator 20/20, rot both-normal 300 (partner psnPackedLaneComponent, as before). Not dead blocks.

## Dec 28 23:20 correction (G): ConstKey__compareOrdered pc ii -> pp
Stock dereferences both args (keyA+0x15c, keyB+0x15c); the spec already passed pointers, only the ledger letters were wrong. ledger_b2_ck.tsv now pc `pp` (md5 28a5a710192a23ba8da1dced3732fbf7; blocks unchanged e4ecea33…). Emulator 21/21, rot both-normal 295. Re-checked all other gap2/tex ledgers with gen_gld_auto.py's deref scan: no other `i` at a stock-dereferenced arg (its flags on psnDecSwap arg2 and gldFlushDataCacheRangeSync arg2 are false positives from `add`; those args are plain ints, checked by disassembly).
