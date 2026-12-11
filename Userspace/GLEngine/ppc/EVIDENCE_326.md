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
