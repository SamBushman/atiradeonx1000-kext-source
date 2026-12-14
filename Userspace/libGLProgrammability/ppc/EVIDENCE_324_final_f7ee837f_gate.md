# #324 final sources f7ee837f: gate evidence (Dec 13, G5)

Final sources for #324 = `f7ee837f` (branch `g324-fix-lAddToTree`) = `origin/final-integ` 1a988edb (F's #336/#338 final + #324 work) + one commit: `_lAddToTree` restored to the 64-bit `reversedAtom2 = _GetReversedAtom(...)` assignment with `rr_ = nodeReversedAtom` (defect found by the GLSL differential, issue #341: the batch edit `(rr_ = (int)call)` made the atom compare use the sign word of r3, 7 preprocessor shaders differed from stock). Image `~/rung3/us_f7ee837f` (sbs md5 2060122f4f5d35d65af0ccc7f4ca33e1, glprog md5 db55ce7571e70cb2c1284bd8e97f1427; build 21:49:48-21:54:15).

## Gate (plain rebuild vs F's final image us_b7f2a7aa = 1a988edb code)
* `otool -tV` + `Tools/userspace/image_diff_classify.py`: exactly one differing function, `_lAddToTree` (68 -> 72 insns, +li2 -srawi1); 0 traps. `evidence_324/image_diff_b7f2a7aa_vs_f7ee837f.tsv`.
* `nm -u`: identical, 64 symbols.
* `_lAddToTree` vs a42e8658 (pre-batch image), per instruction: identical except two register moves of the exit-r3 tracking; the compare is `li r4,0 ; cmpw r27,r3` again (the broken image had `srawi r4,r3,31 ; cmpw r29,r4`).
* GLSL differential, stock vs image (`glsl_test_api`, `~/rung3/g181/gate_glsl_f7ee837f/`): newsh 75/79 identical, 4 different; 141: 5 different; 403: 216 identical, 187 different. The DIFF name sets equal a42e8658's in all three (4 / 5 / 187 names). Rebuilt-vs-rebuilt (a42e8658 vs f7ee837f): 79/79, 141/141, 403/403 identical. No `pp_*` shader differs.

## v_longident.vert signal 10 vs 11 flake (stock-intrinsic)
`v_longident.vert` (141 set) crashes in BOTH the stock and the rebuilt image after identical output (a stock bug reproduced); which signal each process dies with varies run to run (10 or 11), also in the stock. 15 reruns of the single shader:
| image | runs | both die, same signal (counted identical) | differing signal (counted "crashed") |
|---|---|---|---|
| a42e8658 (pre-batch) | 6 | 4 (11,10,11,10) | 2 (stock 11 / rebuilt 10) |
| 119bd566 | 3 | 2 | 1 (stock 10 / rebuilt 11) |
| f7ee837f | 6 | 5 | 1 (stock 10 / rebuilt 11) |
It occurs on the pre-batch image at the same rate, so it is not introduced by the batch; the suite's "1 crashed" in one run of the 141 set is this flake.

## SEMANTIC / width-op audit of the image diff a42e8658 vs final (151 changed functions; run on 108004e8, rerun on f7ee837f in the next file revision)
Only these rows are SEMANTIC or contain a width mnemonic (`srawi extsb extsh rlwinm cmpw/cmplw` ...) in their delta:
| function | verdict |
|---|---|
| `_lAddToTree` | real defect (#341), fixed |
| `_InterpreterTextureSamplerSampleTexel1D/2D/3DFromLevel` | F's f1-class change (32c03b60): f1 rows pending |
| `_PPCConstantsAndScratchInitialise` | `bl` -> `b` tail call; stock exits `bl noise-init; ... blr` so r3 and f1 are the callee's; F13 imp row (ret `d`) PASS |
| `_PPCRuntimeCompilerTestConditionRegisterAV` | stack spill became a register copy (rr_ edit); F13 row PASS |
| `TInfoSinkBase::append` x4, `_unlinkScope__body` | `rr_` keeps `this`/`scope`: `this+4` is an address now, not a reload; F13 rows PASS |
| `BindingTable::FindAttribBindingLocationByName`, `FindClientUniform...` | F's #336/#338 rewrite |
| `TAllocation::checkAllocList` | `checkAllocList_v12_proof.md` |
The remaining listed deltas are `or.` split into `or`+`cmpwi` (no width change).
