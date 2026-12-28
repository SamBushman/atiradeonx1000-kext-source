# spec_lint (Dec 28): native-parser limit lint for fnfuzz graph specs
`spec_lint.py SPEC...` mirrors load_graphspec limits (proof-ledger fnfuzz.c): type/tname refs <=31 chars (the coordinator's
"96" field cap is stale: GMAXF is 512), func name <=95, ret/out/g* names <=47, line <=8191 bytes, <=80 tokens/line (silent drop),
<=16 args/func (unchecked overflow), pick <=64, fnq/retpick/out values <=8, types<=160, funcs<=1100, g-directives<=64,
every referenced type defined. It is a mirror, not the native parser: it must be updated if fnfuzz.c limits change.
Wired into gleng_f277_cov_specs_dec28/build_overlay.py (fails the build) and sd.sh (refuses to run).
Result over all 83 .spec files in the branch: 73 ok, 10 FAIL = ov4..ov13 only (DRE_CTX{A,B}__glDrawRangeElements_{,CVA_}Exec
names 34/38 chars). Every spec handed to H other than the ov series passes (rev-3 glprog fnq specs, j345/j346 specs, gleng_4rows,
g4 rows). Emulator unchanged by H's rename: ov7 vs ov7r on both DrawRangeElements rows are identical (EMU-CREDITABLE 70/70 normal,
16/16 blocks; CVA ROT-WEAK-DTB rot_dt 17). md5: ov7r 24f42e4c5241b11a3e0c498826f15ea5, ov12r bd0fc81ccb498023fbe5c971f28aa8af (match H's).
The rows/*.func sources now use DRE_CTX{A,B}_EX / _CVA, so future overlays are clean.
