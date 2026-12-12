# #326 - float-declared locals used as integer / pointer words (GLEngine corpus)

Detector: `Tools/userspace/f2u_audit.py` (every float/double local; its `GH_F2U(x)` uses classified as store-word-copy / address-arithmetic / int-compare-or-bitop / pointer-cast;
a hit = any use in the last three classes). The `x == 0` check was a separate grep.
441 `GH_F2U` sites in all 55 parts; every site not in the lists below is a store-word-copy / argument pass (a float value written into an int slot - the bit copy stock does with stfs/stw).

## Pre-fix hits (12 rows -> 9 after the fix)
| function | local | context | classification |
|---|---|---|---|
| `_gleUpdateLightRGBASums` (part_004) | `linkedMaterial` | address-arith x16, `== 0.0` | **DEFECT** (the #326 pointer; stock `lwz`+`cmpwi`). FIXED: `int linkedMaterial` |
| `_gleSetAttrib` (part_007) | `copiedFloatThenLoopCountThenMaskWord74d8`, `maskWord74dc` | loop count/mask words, `!= 0` | **DEFECT** (integer counter + mask word in a float; stock lwz/stw/cmpwi/mtctr). FIXED: `loopCountThenMaskWord74d8`, `maskWord74dc` are `int`; the float copy loops keep a float |
| `_gleVectorNormalizeNO` (part_001) | `lengthSquaredThenOutputZ` | bitop (rsqrt magic `0x5f375a00 - (bits>>1)`) | benign: genuine float value, integer bit trick on its bits is what stock does (`stfs`/`lwz`) |
| `_gleSphereGenST` (part_053) | `dotThenDoubledThenReflectZPlusOneThenLengthSquared` | same rsqrt magic | benign: genuine float value, same bit trick |
| `_gleGetHistogram` (part_044) | `componentTemp1..4` (8 sites each) | shift/mask byte swap | benign: float data read as words and byte-swapped; lwz/stw carriers, no float arithmetic or compare applied to the swapped words |
| `_gleHalfFloatFilter1/2/3` (part_054) | `average` / `filteredValue` x5 | `& 0x7f800000` exponent test | benign: genuine float value, exponent bits extracted as stock does |

Result: two defects (both fixed), seven benign functions with the reason. After the fix the detector lists only the benign rows; `x == 0` tests of integer-carrying floats: none left.
Limit: the detector finds floats that pass through `GH_F2U`; an integer loaded into a float local and used only as a float (never through GH_F2U) would not appear. The remaining float locals assigned from `*(int *)`/integer arrays were checked by grep and none is compared or used in address arithmetic.

## Criterion 2 as worded: fnfuzz row 155, NaN mode, 100 trials, original `npn` ledger (Dec 11)
Row 155 of the original plain GLEngine ledger (`~/rung3/gleng_fz/gleng_plain28.tsv`) is `_gleUpdateLightRGBASums` (`npn`, ret v); the row is kept with its id 155 (ids seed the arguments) and its rebuilt address retargeted with `gleng_ledger_retarget.py` to each image's nm (`evidence_326/led155_*.tsv`). Harness `fnfuzz_F` (md5 5069e161925e75325eae76240b354cfe), stock `gleng_GLEngine`, `FNFUZZ_NANMODE=1`, 100 trials, the fork-C environment of the F sweeps (script `evidence_326/r155.sh`, outputs `evidence_326/r155_*.result.txt`).
| image | result |
|---|---|
| new m326 `602133372b3040fe69277a7668ffc913` | **0 differ**, 0 uninformative, 0 nondeterministic: PASS |
| stock copy (`stockcopy`, md5 02f4a285…, rebuilt addr = stock) | **0 differ**: PASS (control) |
| previous image `6fce4f61…` (known-bad) | **1 differ / 100** (trial 10, stock st=11 vs rebuilt st=0): flagged |
| stock copy with the `beq` at 0x2f2b0 inverted (`bad_a`) | **18 differ / 100**: flagged |
Row 155 alone sees the defect at a low rate (1/100 on the old image); the graph spec above (`gleng_lightsums_spec.txt`, NULL / 0x80000000 / non-NULL pointer sets) sees it at 14/100.

## Corpus audit, full hit list after the fix (HEAD of this commit; `Tools/userspace/f2u_audit.py Userspace/GLEngine/ppc`, raw output `evidence_326/f2u_hits_post_fix.tsv`)
The detector prints every float/double local with a `GH_F2U` use that is address-arithmetic, int-compare/bitop or pointer-cast: 9 rows (8 functions after the fix; the two defect functions no longer appear).
| row (part, function, local) | uses | classification | stock evidence |
|---|---|---|---|
| part_001 `_gleVectorNormalizeNO` `lengthSquaredThenOutputZ` | 1 bitop | benign: float value, the rsqrt magic `0x5f375a00 - (bits>>1)` on its bits | stock 0x7710 `stfs f1,-0x20(r1)`, 0x7714 `lis r0,0x5f37`, 0x7718 `lwz r2,-0x20(r1)` |
| part_044 `_gleGetHistogram` `componentTemp1`..`4` (4 rows, 8 sites each) | shift/mask | benign: float data read as words and byte-swapped, carried only by lwz/stw, no float compare or arithmetic on the swapped word | stock is lwz/stw word moves in the same function (0xd2d90.. region); no `fcmp` on these |
| part_053 `_gleSphereGenST` `dotThenDoubledThenReflectZPlusOneThenLengthSquared` | 1 bitop | benign: same rsqrt magic as above | same stfs/lwz/`lis 0x5f37` pattern |
| part_054 `_gleHalfFloatFilter1` `average` | 5 bitop (`& 0x7f800000`) | benign: exponent bits of a real float value | stock 0xf7f58 `lis r24,0x7f80`, 0xf7f7c `stfs f31,0x40(r1)`, 0xf7f80 `lwz r0,0x40(r1)` |
| part_054 `_gleHalfFloatFilter2` / `3` `filteredValue` (2 rows) | 5 bitop each | benign: same pattern as Filter1 | same |
Pre-fix list (12 rows) and the two defects are in the table above. The remaining check of the limit stated above (integer loaded into a float local and used only as float) is by grep, not detector; nothing found.
