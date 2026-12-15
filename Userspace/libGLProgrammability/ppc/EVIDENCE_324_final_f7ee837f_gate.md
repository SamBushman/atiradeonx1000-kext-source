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

---
# Stage 2 (Dec 13-14): criterion 3 on f7ee837f, one corpus at a time
Common definitions. "Same outputs" = twin (COVERAGE=1 image of the same sources + an empty build-tag commit, so the image directory differs) and head produce the same pass/fail and the same DIFF name set, test by test, in the suite below; it is stated only from the suite, never from the image diff (a COVERAGE image differs in every function: GLDriver 3741 of ~4600 functions differ, 1129 of them also lose instructions because the entry/exit hook changes the frames). Coverage = functions entered by some process of the suite (`COV_FILE`, `Tools/userspace/test_coverage.py`) / functions of the corpus.

## glprog (libGLProgrammability): head us_f7ee837f vs twin us_9560a864
Suite (`cov324/final_f3.sh`, logs `evidence_324/final_stage/glprog_suite_logs.txt`): glsl_test_api stock-vs-head and head-vs-twin on newsh 79 / glsl141 141 / glsl403 shaders_real 403 (+ stock-vs-stock control), glprog_test (78 PPParser parses), interp_emulator_test --diff (39 programs, 31 run), interp_noise_test (3349 lines), fnfuzz rz/plain/ctx/imp 12 trials, head and twin.
| test | head | twin | same |
|---|---|---|---|
| GLSL head-vs-twin newsh / 141 / 403 | - | 79/79, 141/141, 403/403 identical (141: `v_longident` crashes in both: stock's bug) | yes |
| GLSL stock-vs-head DIFF sets | newsh 4, 141 5 (+1 crash flake), 403 187 different | - | = a42e8658's sets (gate above) |
| glprog_test | 78 parses, 0 differences | same | yes |
| interp_emulator_test | 0 differences (31 of 39 run) | same | yes |
| interp_noise_test | 3349 of 3349 identical | same | yes |
| fnfuzz ctx | DIFF `___initialize_Cplusplus` (stock `st=0`, rebuilt `st=31`: crt filler) | same | yes |
| fnfuzz imp | 10 DIFF (`TInfoSinkBase::append` x2, `Ss::assign` x3, `Ss::operator=`, `reserve`, `insert` x2, `_Rep::_S_create`, `_Rep::_M_destroy`; the 11-of-12 / 1-of-12 libstdc++ stack-fill class of F13) | same names | yes |
| fnfuzz rz | 0 DIFF | 1 DIFF `_pow_10` | **differs, explained below** |
| fnfuzz plain | 1 DIFF `ConstantAllocationListD4Ev` ("rebuilt reads uninitialised stack", 1 of 12 trials) | 0 DIFF | **differs, explained below** |
* **`ConstantAllocationListD4Ev`**: 0 DIFF in 300 trials on head AND twin (`final_covfix/flake.log`): stack-fill noise of the 12-trial run.
* **`_pow_10`** (rz row): the ledger typed it `i` although the function returns a double (corpus `double _pow_10(int)`, `part_019.c`); r3 is dead at its exit, the head equals stock's leftover by luck, the twin's differs (300 of 300). Retyped `d`: 600 trials head 0 differ; twin 1 differs (trial 290, rebuilt signal 14 = the harness watchdog: exponent `0x50014d80` is a ~42 million-iteration loop); with `FNFUZZ_ALARM_US=600000000`: twin 0, head 0, stock-address stock-copy control 0 differ (`final_covfix/pow2.log`).
* **Ledger return-type scan** (`Tools/userspace/ledtype_scan.py`: corpus declaration vs ledger column 7, by stock address; `ledtype_asm.py`: every stock `blr` preceded by an f1 write): the glprog ledgers carried 12 floating-point-return rows typed `i`/`v` (rz 11, plain 7, ctx 1, imp 2 + one reverse mismatch): `CalculateLambda1D/2D/3D`, `SampleTexel1D/2D/3DFromLevel`, `InterpolatedNoise1D/2D/3D`, `_pow_10`, `_glp_strtod`, `_lBuildFloatValue`; reverse: `_PPCConstantsAndScratchInitialise` typed `d` but stock ends with the call to the void `_PPCNoiseGeneratorInitialise` (weak row, passes). The generator is right (`fnfuzz_gen.py` lines 75-78 `FPRET`, line 388, #257); the stale ledgers predate it (the committed `Tests/userspace/fnfuzz/{glprog,gld}.tsv` and every ledger made by `gleng_ledger_retarget.py`, which copies column 7). Rerun with the 12 rows typed `d`, 300 trials, head and twin: rz 11 functions 6600 trials 0 differ both; plain 7 functions 4200 trials 0 differ both; ctx 1 and imp 1: 0 differ both (`dd.log`).
* **SampleTexel1D/2D/3DFromLevel f1 rows** (`out15_f1fx`, FLOATARGS 0 and 1): f7ee837f, stock-copy control, rotated control and a42e8658 all PASS; mut2 FAILs all three; MUT3 IDs 70 and 72 FAIL (one function each), 71 and 73 PASS. No row separates f7ee837f from a42e8658: class B.
* **SEMANTIC/width rescan on f7ee837f** vs a42e8658: 151 changed functions (3 MOVES-only added vs the 108004e8 set: `_CPPpragma`, `yy_get_next_buffer`, `_eval`; 3 gone because reverted: `_AddOpToJumpTable`, `_EmulateOp`, `newParam`); the 12 SEMANTIC rows are exactly the table above (the `_lAddToTree` defect is fixed in this image).
* **Coverage** (this suite only, `test_coverage.py` on `cov.bin`): **1378 of 2045 corpus functions entered (67.4%)**; 260 are asm/toolchain functions that are not instrumented, so 1378 of 1785 instrumented functions (77.2%); 407 not entered (static reasons in `evidence_324/final_stage/test_coverage_glprog_suite_f7ee837f.tsv`: 303 no static blocker, 265 call an import, 28 atomic/cache, 24 indirect call). The committed `test_coverage.tsv` row (1439 entered) was produced earlier by the wider `cov_suite.sh` (load/export tests, constants, atomic, patch-site, atexit, libGL dispatch drives); it was not rerun on f7ee837f and is not overwritten; the 61 functions it has that this suite lacks are the wider suite's drives.

## GLDriver: head us gld_f7ee837f vs twin gld_9560a864
Build checklist (G5 otool/nm): 2 traps in each image = the same two stock filler words (`orph_9aa4`, `orph_9b68`) as the previous image gld_159171a8; `nm -u` head vs 159171a8: +`_dladdr` (#334 `_gld_atexit_shim`); twin vs head: +`_open`, +`_write` (the hook). head `__text` 0x1c8148, twin 0x1fd2a0.
Image diff head vs 159171a8 (15 functions; head = GLDriver image of the final sources; 159171a8 predates these GLDriver commits), each mapped to its commit by comparing the function's source body at every commit between the two shas (`map_fn_commits.py`):
| function | class | cause |
|---|---|---|
| `Scheduler__selectNextNode` | FRAME | 1aa06811 (#335 dropped call arguments) |
| `atifsReplayProgram` | FRAME | 90fa1757 (#335 third parameter) |
| `gld_bindProgramObject` | MOVES | 90fa1757 |
| `ffvpSelectLitProgramVariant`, `ExportValue__ctor_124e68`, `ExportValue__ctor_1250dc`, `atifsFreeShader` | MOVES / REGALLOC | 1aa06811 |
| `Scheduler__isNodeReady` | REGALLOC | 68e89b7a |
| `IRInst__accept` | MOVES | b41e4d99 (r3_live_ret bctr tail) |
| `ilRewriteForTextureState` | SEMANTIC (2392 -> 2384 insns) | f92dad71 (#332 case 0x28 sizing bonus removed) |
| `_gld_atexit_shim` | SEMANTIC | 62f2de54 (#334, `link_config/gld.json`, not a corpus part) |
| `KhanPs__createSchedModels` | FRAME | source unchanged; the diff is the landing-pad fragment that follows it in the image: 6ffaa250 / 0d9baa71 (`LandingPad__resume_127fd8`) |
| `FudoPs__vslot69_shouldFlattenIf`, `R300VMachineAssembler__vslot14_assembleInstruction` | MOVES | source unchanged: one trailing `nop` moved + branch target addresses (+0x50 text shift) |
| `arbProgramIrToText` | MOVES | source unchanged: intra-function branch target addresses (88 normalised lines; first lines read, remainder not) |
Ledgers: the committed `Tests/userspace/fnfuzz/gld.tsv` is stale (50 rows `FUN_*` not in the image symbols: `evidence_324/final_stage/gld_committed_ledger_dropped_rows.txt`; 7 floating-point-return rows typed `v`: `powerOfTenDouble`, `gld_gatherProgramConstants`, `IRInst__literalForLane`, `constantZeroFloat`, `outputScaleFromExponent`, `mulFloatZeroAnnihilates`, `KhanPs__vslot56_scaleFloat`). Used instead: F's fresh ledgers `~/rung3/fnf_F/full/full_gld{,ptr,ret}_{rz,ctx,imp}.tsv`, retargeted to both images with `gleng_ledger_retarget.py` (0 rows dropped of 5800); `ledtype_scan.py`: 0 mismatches (the 16 floating-point rows of `full_gldret_rz` are `d`).
`gld_test` (63 of 63 exports resolve, both images dlopen): PASS head and twin. fnfuzz: 12 trials per row, `FNFUZZ_FLOATARGS=1`, alarm 2 s, head and twin, queue order ret_rz, ret_ctx, ret_imp, gld_imp, gld_ctx, gldptr_imp, gldptr_ctx, gldptr_rz, gld_rz (results in the next revision as each finishes).
Findings in `gldret_rz` (stock vs rebuilt; 300-trial reruns of the four DIFF functions, head / twin: `final_gld/ret.log`):
* `arbfpFetchParameterValue` (r3, 99 of 300 both): dead return, F's `EVIDENCE_fnfuzz.md` 22.17: stock callers 0x87870 (next callee starts `stfs f1; li r3,0`) and 0xb14a8 (`or r3,r23,r23` overwrites): void-by-evidence.
* `gld_updateInverseMatrix` (f1 `3ff0...` vs 0, 113 of 300 both): f1 dead: single epilogue 0xa89f0, f1 left by the determinant arithmetic (0xa8714, 0xa872c, 0xa87f8, 0xa8890); the two stock callers (0xaa3a0, 0xab520) run on to the next `bl` (0xaa3fc, 0xab52c) without reading f1; no data word holds the address; the corpus declares `double` over a bare `return;` (Ghidra typing). Source unchanged in the range.
* `ildisPrintDestinationOperand` (stock r3 `50077e68`, rebuilt `1a6e0002`): twin only (head 0 of 300, twin 99 of 300). Stock r3 is dead: all 14 stock call sites (0xddab8, 0xddb34, 0xddb98, 0xdfc3c, 0xdfc74, 0xdfcd8, 0xdfd10, 0xdfd48, 0xdfdd4, 0xdfe1c, 0xdff28, 0xdffa8, 0xe009c, 0xe01bc) overwrite r3 right after the call: **void: all 14 stock callers overwrite r3** (#324 criterion 1, no source edit). The head ends `bl ildisPrintDestinationWriteMask` + epilogue + `blr` (r3 = the callee's, matching stock's tail by luck); the twin ends `bl ildisPrintDestinationWriteMask` (0xfe32c), `bl ___cyg_profile_func_exit` (0xfe338), epilogue: the coverage hook overwrites r3 in a dead register. **This is the one stated exception to "same outputs" for GLDriver.**
* `outputScaleFromExponent` (head 7, twin 15 of 600): the function is a one-line table lookup, `lfs f1, table+4*exponent`; the ledger passes arbitrary exponents (e.g. `0x800000`): the read lands 32 MB beyond the 7-entry table, in memory that is mapped in one image and not in the other. Proof, trial 10, one process (`FNFUZZ_ONE=R:10 FNFUZZ_ONERUN=1`, `os/one_R10_*.out`): without a mapping the head run has both images status 11 and the twin run has stock 0 / rebuilt 11; with `FNFUZZ_MAPZERO` over the effective-address pages (stock `0x043b49ec` = stock base `0x2205000` + 0x1af9ec + 0x2000000; head rebuilt `0x04703b74` = base `0x252e000` + 0x1d5b74 + 0x2000000; twin rebuilt `0x05212b74` = base `0x3008000` + 0x20ab74 + 0x2000000) both images return status 0 with equal r3 and digest. The mode-1 f1 differences (head trial 23, exponent `0x40000`) have the same mechanism but I did not repeat the MAPZERO run for them. F's range-limited `gld_outscale_spec.txt`: 0 of 300.

## GA / VA / libGL: heads us_f7ee837fall (sources of f7ee837f), twins us_5b019c29all (COVERAGE=1)
Builds `build_userspace_images.sh` (heads 04:16:41-04:22:09, twins 04:22:21-04:28:25 G5): GA 0/0 traps, `nm -u` 31 / 35 (twin adds the hook's `_open`, `_write`, `_getenv`, `_dladdr`); VA 0/0, 24 / 28; libGL (sbs) 0/0, 4 / 8. The GA head md5 `82bb0231...` equals F's final GA image of EVIDENCE_fnfuzz.md 22.17. Ledgers: F's `full_{ga,va,libgl}_{rz,ctx,imp}.tsv` retargeted to both images (0 rows dropped; `ledtype_scan.py`: 0 return-type mismatches in all nine). Suite = `final_us.sh` (log `evidence_324/final_stage/us_suite.log`); fnfuzz 12 trials per row, FLOATARGS=1, alarm 2 s, imp with the interposer and `nargs_<c>.tsv`.
| corpus | test | head | twin | same |
|---|---|---|---|---|
| GA | `ga_test` | PASS (2162688 inputs 0 differences, format table identical) | same | yes |
| GA | `ga_probe_test` | PASS (`_Probe` 0, order 2000) | same | yes |
| GA | fnfuzz rz / ctx / imp | 11 / 13 / 22 functions: 0 differ | same | yes |
| VA | `va_test` | PASS (renderer-info buffers identical) | same | yes |
| VA | `va_create_test` | PASS; output of head and twin identical (`diff` empty) | same | yes |
| VA | fnfuzz rz / ctx / imp | 35 / 11 / 35 functions: 0 differ | same | yes |
| libGL | fnfuzz rz / imp | 0 differ (890 imp functions, 888 uninformative: the stubs fault at once on random arguments) | same | yes |
| libGL | fnfuzz ctx | DIFF `___initialize_Cplusplus` (crt filler, as in glprog) | same | yes |
| libGL | `libgl_dispatch_test` (888 entry points, seeds 0 and 1) | 888 of 888 recorded | 888 of 888 recorded, **797 functions differ** | **no** |
**libGL twin vs head, dispatch test.** The test records, per entry point, what the stub passes to the dispatch slot; a position is live when it differs between the two seeds. Over the 888 functions the head has 5606 live positions; **2743 of them are not preserved by the twin** (797 functions; e.g. `glBindTexture` slot 24: gpr position 6 `5a000000` / `5a010000` in the head, 0 in the twin). Cause (static, not yet confirmed by a test): the libGL corpus functions are register-forwarding stubs (748 of 897 functions have `fwdReg*` parameters that the C body never uses); the instrumented prologue loads r3/r4 for `__cyg_profile_func_enter` and calls it, and gcc keeps only the incoming registers the body uses, so the forwarded registers are lost. The twin's libGL dispatch is therefore not equivalent to the head's; the same instrumentation consequence applies to GLDriver's `passThroughR*` functions, where the fnfuzz imp/ctx rows (which compare the forwarded values) showed no difference. Remedy proposed (not done): exclude the forwarding stubs from instrumentation (`no_instrument_function`, as for `LandingPad__resume_127fd8`) and take their coverage from the head dispatch run (888 of 888 entry points called).
**Coverage** (`Tools/userspace/cov_by_ledger.py`: corpus ledger rows -> twin `nm` symbol -> entered by some process of the suite; the committed `test_coverage.tsv` rows came from `test_coverage.py` with RANGES that exist only for glprog on this machine): GA 33 of 40 instrumented functions entered (80 ledger rows; 40 not instrumented = asm/toolchain); VA 72 of 82 (120 rows); libGL 890 of 896 (897 rows).

## Stage 3 (after the G5 hard reset, 12:36 G5 clock): finished jobs, F344 (fork-checked), ulimit -u 280, rc=0, no FATAL line

Image names: head = gld_f7ee837f / us_f7ee837fall; twin = gld_5916002aall (COVERAGE=1, forwarded-register exclusion 121 functions) / us_75008275all libGL (COVERAGE=1, all 897 libGL functions excluded). Outputs (DIFF/summary lines only): evidence_324/final_stage/relaunch/*.summary; job log relaunch_log_1332.txt (13:32 G5 clock). Every job below ended rc=0, fatal=0. Earlier runs (08:18-09:21) are NOT in this table (process cap, see proc_cap_note.md).

| job (ledger) | head | twin | DIFF names head / twin | classification |
|---|---|---|---|---|
| gldret_imp (4 fn, 48 trials) | FAIL 1 differ | FAIL 1 differ | arbfpFetchParameterValue / same | r3 dead (callers 0x87870, 0xb14a8, F's 22.17): identical head and twin |
| gldret_ctx (10 fn) | PASS 0, 7 uninformative | PASS 0, 7 uninformative | none | identical |
| gldret_rz (35 fn, 612 trials) | FAIL 2 differ | FAIL 4 differ | gld_updateInverseMatrix, vsdisFormatFloat / same + ildisPrintDestinationOperand, outputScaleFromExponent | updateInverseMatrix: f1 dead (single epilogue 0xa89f0; callers never read it). vsdisFormatFloat: rebuilt st=10 on wild arguments in both head and twin (stock-vs-head, F's parity job, identical head/twin). Twin-only: ildisPrintDestinationOperand = void, all 14 stock callers overwrite r3, the twin's entry/exit hook call clobbers it (the stated GLDriver exception to 'same outputs'); outputScaleFromExponent = layout-dependent out-of-range table read (exponent 0x800000), status 0 with equal r3 and digest in both images under MAPZERO (earlier proof, earlier in this session) |
| gld_imp (144 fn, 1728 trials) | PASS 0 differ, 33 uninformative | FAIL 1 differ | none / _gldCreateBuffer | twin st 14 = 2 s watchdog under load, labelled 'READS UNINITIALISED STACK' by the harness: NOT a result until rerun alone at a 30 s alarm (pending) |
| gldptr_imp (94 fn, 1128 trials) | PASS 0, 20 uninformative | PASS 0, 20 uninformative | none | identical |
| libgl_rz (1 fn: __dyld_func_lookup) | PASS, row uninformative | PASS, row uninformative | none | row cannot detect anything (faults on random arguments in both; stock-copy control also uninformative) |
| libgl_ctx (1 fn: ___initialize_Cplusplus) | PASS 0 differ, informative | PASS 0 differ | none | identical |

libGL fnfuzz controls (F344, rc=0): mismatch ledgers on the head image MUST differ: mis_rz 12/12 trials differ, 'RESULT: FAIL'; mis_ctx 12/12 differ, 'RESULT: FAIL'. Stock-copy control (image = copy of stock libGL, rebuilt column = stock - 0x92f27000) MUST show 0 differ: stk_rz PASS (0 differ, row uninformative), stk_ctx PASS (0 differ, informative).

libGL dispatch (head us_f7ee837fall vs twin us_75008275all, 12:43 G5): 888 functions, 888 records on both; live positions 3783 (unscrubbed), 3817 (scrub a5a5a5a5), 3817 (scrub c3c3c3c3); differing in the twin 0 in all three; the two scrubbed differing sets identical (empty). WHAT IT DOES NOT SHOW: the twin has no instrumentation at all in libGL (all 897 functions excluded), so head-vs-twin is a near-self-comparison: it shows the hook/build did not change libGL's dispatch interface, not that instrumentation works on libGL. libGL COVERAGE comes entirely from the head dispatch run (888/888 entry points called), none from the twin.

Pre-exclusion reason (kept): twin 5916002aall with the fwd*/stale* rule only, unscrubbed 116 stack positions in 97 functions, scrubbed 133 in 94 functions, 0 gpr/fpr, differing set identical under two scrub constants; cause (static, not tested): the instrumented stub calls the dispatch function with bctrl instead of the head's tail call, so the callee runs 0x50 lower and sees a different frame; declared stack arguments are identical (glCombinerOutputNV stack words 3c 40 44 in head and twin).

## Stage 4 (G5 15:20-15:40, Dec 14): jobs finished since ca5cdd65

Per-job summaries (fnfuzz line, RESULT, IMP exercised counts, every DIFF line) are in `evidence_324/final_stage/relaunch/*.summary`; job list with rc/FATAL in `relaunch_log_1520.txt` (all rc=0, fatal=0).

### vsdisFormatFloat trial 10 (gld_imp/gldret_imp/gldret_rz, head and twin): PROVEN harness artifact, not a rebuilt defect
- Wild arg: outText (3rd arg, r5) = 0x01eb7b33. Rebuilt faults at vsdisFormatFloat+136 `stbx r2,r22,r10` (first-digit store to outText), protection failure at 0x01eb7b33 (gdb-696, FNFUZZ_ONE=R:10, `gdb_vsdis_head.txt`).
- Stock executes the same store: gdb FNFUZZ_ONE=S:10 faults at stock 0xcdcd0 `stbx r2,r25,r10` (r25=outText), same address 0x01eb7b33. No stock guard/bound exists in the disassembly of 0xcdc3c..: the code paths are instruction-for-instruction the same up to the store.
- Why the forked harness shows stock st=0: 0x01eb7b33 lies inside stock's own __TEXT (stock image at 0x1d1e000..); `guard_install` (fnfuzz.c:849-857) vm_protect(COPY|RW)s stock text, so the store succeeds. The rebuilt image sits at 0x2922000, address unmapped.
- A/B by run (`vsdis_guard_ab.txt`, G5 15:17, ONERUN trial 10): FNFUZZ_GUARD=1: stock st=0 r3=1a6e0002 / rebuilt st=10. FNFUZZ_GUARD=0: stock st=10 / rebuilt st=10 (agree).
- NOT established: what bounds the real callers' outText (not needed for the verdict; the stock faults identically).

### Not yet classified (listed, NOT claimed as parity)
- gldptr rz/ctx head and twin DIFF rows: gld_emitDirtyStatePackets, ConstantSlots__tryAssignPair, gld_applyPbufferToRenderFlags, gld_fillCapsBlock (10/12), gldTextureFormatLookup, gld_updateSampleCoverage (4/12), arbfpFetchParameterValue. The same rows appear on head and twin (identity), but stock-vs-rebuilt classification is pending: "not established".
- glsl_stock_head newsh (4 DIFF), 141 (5), 403 (~190 .vert files): stock-vs-head GLSL output differences; classification pending: "not established". The glsl_head_cov (twin) runs are separate rows.
- libgl_imp_m: 890 functions, 0 differ, 0 rows with a live trial (all 12 trials fault in both images): PASS proves nothing about behaviour: "not established". libgl_imp_h still running at this push.

## Stage 5 (G5 16:15, Dec 14): classification of the Stage 4 "not yet classified" rows

### GLSL stock-vs-head (403: 187 different, 141: 5, newsh: 4) - 4 diff patterns, all explained; no new root cause
Files: `evidence_324/final_stage/glsl_patterns/` (`glsl403_diffs_first40lines_each.txt`, `glsl403_normalized_residual_counts.txt`, `glsl403_residual_lines.txt`, `glsl403_refine_A.txt`, `pattern_examples.txt`, `ctl2326_*`).
| pattern | files | change (stock -> head) | cause |
|---|---|---|---|
| A temp slot split only | 403: 99 | stock reuses one temp slot (e.g. tmp8) for several live ranges, head gives each its own (tmp17...). After deleting the TEMP line and renumbering, 0 residual lines; every head temp maps to exactly ONE stock temp (0 conflicts in 99 files), stock temps split into 2-4+ head temps (`glsl403_refine_A.txt`) | tiger-opengl2-backport d9e9a761 ("caller temporaries no longer share slots with callee body temporaries", labelled #26) |
| B extra copy of a call's return value | 403: 88, 141: 5, newsh: 2 (`fn_params`, `fn_recursion_mutual`) | after each `CAL` stock copies the result straight to the destination temp (`MOV tmp52, tmp40`), head copies it to a new temp first and then on (`MOV tmp60, tmp43; MOV tmp59, tmp60`): +1 MOV per call, later CAL/IF/ELSE targets +1 (the 8 files with IF/ELSE residuals are only these `# Target` shifts); all 208 residual lines are `MOV`, `IF`, `ELSE` or `CAL` target lines | d1d95cb8 ("copy a function call's return value into a temporary", labelled #23; repo issue #26 "calls of a function with a parameter inside one expression see each other's arguments") |
| C `invariant` accepted | newsh: `qual_invariant` | stock: syntax error, head: parses | deliberate backport behaviour #21 |
| D `.length()` | newsh: `ty_array_unsized` | different error text (stock: dot operator on array; head: needs #version 120) | deliberate backport behaviour #20 |
Control by run (G5 15:54-16:13, image `us_7c3569da` = d1d95cb8/d9e9a761 reverted, md5 e5b78440d7a3688b6e884bf70ecd26dc, vs stock): newsh 77/79 identical (only C and D differ), 141: 141/141 identical, 403: 403/403 identical. So A+B account for every 403 and 141 difference. Not established: that the extra-MOV / split-slot programs EXECUTE identically in general (the q23/q26 probes only); this table compares the generated ARB text. Checked against #8/#9 (sRGB 0x8000), NPOT mask, #132 clamp and #15: none of A-D involve them. No pattern is outside the known set, so no issue is filed.

### gldptr DIFF rows (stock vs rebuilt)
Tools: `evidence_324/final_stage/gldptr_classes/` (one.sh ONERUN S/R + guard A/B, gdb_arena.sh arena dump before/after, gdb_watch.sh, gdb_tab.sh).
- gld_fillCapsBlock (10/12): DELIBERATE DEVIATION. Post-call arena (512 KB) differs in exactly 2 bytes: +0x125 of the caps block (stock 0xb7, rebuilt 0xff: bits 22 and 19 = GL_ARB_draw_buffers / NPOT, #8/#9, stock ORs 0xffb7ffff, rebuilt 0xffffffff) and +0x12e (0x74 vs 0xf4: bit 0x8000 = sRGB, #16, `0x74fc` vs `0xf4fc`). Code and corpus comment cite #8/#9.
- ConstantSlots__tryAssignPair (st 11 vs 0): HARNESS/LAYOUT ARTIFACT, proven. Stock faults in RegKind__flagBit0 (0x126780, `lwz r3,4(r3)`) at base+0x270244: wild kind index 0x8594 (x16) into a table; stock image ends at 0x20e0dc, rebuilt LINKEDIT is 0x9c000 (stock 0x110dc), so the same wild index lands in mapped memory in the rebuilt image. Identical instruction sequence.
- gld_updateSampleCoverage (st 11 vs 0): same `lwzx` with the same wild index (r11 = ((x>>1)-1)*4); table bases differ per image, effective addresses stock 0xa1fab104 (faults) / rebuilt 0xa2bd628c (reads), both inside the reserved region 0xa1435000-0xa4c1d000: whether the page is populated decides it. ADDRESS-DEPENDENT, no code difference found.
- gld_applyPbufferToRenderFlags, gldTextureFormatLookup: both read `textureFormatTable` (36-byte entries) with a wild index (0xdc / 0xff) beyond the last real entry (entry 220 holds image-address words 0x01ef8e64 stock vs 0x02b0c954 rebuilt); entries 0-219 differ only in image-address-valued fields (15 entries). The differing arena bytes are written by gld_updateDrawBufferConfig (`stw r7,9020(r11)`, 0x0813 vs 0x0a0a) from those words. ADDRESS-DEPENDENT; entry count of the table not established.
- gld_emitDirtyStatePackets (st 11 vs 0, 1/12): NOT established. In isolation (ONERUN, gdb) both images fault at the same gld_updateSampleCoverage `lwzx`; fnfuzz restricted to this function gives 0 differ twice; the DIFF occurs only inside the full gldptr_ctx sweep, so it depends on process state left by earlier rows. Mechanism not shown.
- arbfpFetchParameterValue: r3 differs (stock returns arg0, rebuilt 0x1a6e0002), digests equal: same row as the gldret row accepted at 13:50.
- status-14 rows: none among these.

## Stage 6 (G5 16:30, Dec 14)

### status-14 rows rerun alone at a 30 s alarm (`relaunch/s14.sh`; fnfuzz_F344b, ulimit 280, rc=0, no FATAL; outputs `relaunch/s14_*.out`)
All 4 rows with st=14 in my outputs: `_gldCreateBuffer` (gld_imp twin), `_InsertLabel` (gpfz_plain twin), `_examine_objects` (gpfz_ctx twin, gpfz_imp head). At 30 s: 0 differ in all four. They are not DIFFs and are not counted (the 2 s watchdog under load produced the st=14 and the "READS UNINITIALISED STACK" label).

### libgl_imp_h / libgl_imp_m
890 functions, 10680 trials, 0 differ, 888 uninformative, **0 of 890 rows with a live trial** on both head and twin: PASS proves nothing about libGL behaviour (exercised rows: 0). Not established.

### New DIFF rows from jobs finished since Stage 5 (`relaunch/*.summary`, `gldptr_classes/rowdiag_gld_rz_h.txt` = per-row ONERUN statuses, gdb fault pc/address, arena byte diffs)
| row (ledger, trial) | class | evidence |
|---|---|---|
| RegKind__laneCount, laneSourceCount, flagBit6, vectorWidthKind, Table1ea904__hasFlag0x11, SelectWord__isDefaultAfterCanonicalise (gld_rz, head+twin) | wild table index, image layout | stock faults (st=11) at a table load with an address past its image / in the unpopulated shared region (0x01f478f4, 0x01f87904, 0x01f47904, 0x8fb8d014, 0x8f507624, 0x01f68804); rebuilt reads mapped memory (bigger LINKEDIT). Same code shape (`rlwinm idx*4/16; lwz/lwzx table`). Not run with the mapping proof of vsdisFormatFloat. |
| OpcodeTemplate__tableOffsetForIlOpcode | same class, reversed | rebuilt faults at 0x032f299c (past its image), stock reads mapped memory |
| Program__interpSlotOfIlType, laneKindOfIlType, laneKindOfInterpSlot, RegKind__flagBit7 | wild table index, r3 only | `lwzx r3,r4*4,table` returns table[wild]: stock 0x018c0000 / 0x1a6e0002 / 0x92be0014, rebuilt 0 / 0x946 / 0x9e029d03; arena digests equal; 0 arena byte differences |
| Program__allocateBitSetIndex | harness artifact (guard) | gdb without guard: both images fault at 0x01e5ccfc (stock text store) |
| gld_getTextureFormatInfo | address-dependent | index 102 in both; table entry 102's +0x10 word is an image pointer (0x01d5e510 stock / 0x02965 8530 rebuilt); stored value is `word & 0x3f` (0x15 vs 0x16) |
| R300SchedModel__vslot12 (gld_ctx head) | wild table read, rebuilt faults | read at 0x032abe14, `RegKind__flagBit0`-style table load in the rebuilt image |
| gld_emitDirtyStatePackets (gld_ctx head+twin) | not established | see Stage 5 |
| psnDumpPixelShader trial 3 (gld_rz) and scDumpPixelProgramPsn trial 6 | **candidate rebuilt-kext-defect: issue #347** | stock runs 6254 records and faults at the arena end in every stack fill, rebuilt stops after record 1874; scDumpPixelProgramPsn: rebuilt faults for fills 5a5a5a5a/12345678/a5a5a5a5 at psnDumpPixelShader+9408, stock never; stock uses signed compares (`cmpwi/ble+`, `cmpw`) and a `[r29]==1` continuation, rebuilt `cmplw` and `beq`. Root cause not isolated; body `issue_347_body.md` |
| gld_updateSampleCoverage trial 1, psnProgramToDecoded (gld_rz) | not established | both st=0, arena differs in 7 / 8 bytes (offsets in rowdiag file); mechanism not traced |
| gpfz_imp head+twin (`TInfoSinkBase::append` x2, `Ss::assign` x3, `Ss::operator=`, `reserve`, `insert` x2, `_Rep::_S_create`, `_Rep::_M_destroy`) | not established | identical names head and twin, r3 and digest equal, only the import-call trace hash differs (imports: pthread_mutex_lock/unlock); F13's libstdc++ stack-fill class; the traced argument was not read |
| gpfz_rz twin `_pow_10` | known #324 class | ledger typed `i`; twin differs 12/12 (hook clobbers r3), head 0 |
| arbfpFetchParameterValue, gld_updateInverseMatrix, outputScaleFromExponent, ildisPrintDestinationOperand | as accepted 13:50 | r3/f1 dead |
Glued-line check (coordinator, 15:30): for every pulled .out the anchored `^DIFF ` count equals the `fnfuzz:` differ count; the extra matches of an unanchored `DIFF ` are `NDSUM` prose lines; 0 glued DIFF lines.

### Coverage (hook-entered functions of the twin, merged over the finished jobs; `coverage_final/cov.py`)
| corpus (twin) | functions in twin `nm` | entered | excluded from instrumentation | % of instrumented set | % of whole set (excluded counted not covered) |
|---|---|---|---|---|---|
| GLDriver gld_5916002aall | 4473 | 2558 | 121 | 58.8% (of 4352) | 57.2% |
| glprog us_5916002aall | 1933 | 942 | 6 | 48.9% (of 1927) | 48.7% (**gpfz fnfuzz jobs only; GLSL / glprog_test / interp suite runs wrote no COV_FILE: suite coverage of this twin NOT MEASURED, UNCOVERED**) |
| GA | 46 | 34 | 0 | 73.9% | 73.9% |
| VA | 88 | 74 | 0 | 84.1% | 84.1% |
| libGL us_75008275all | 897 | 0 (all 897 excluded) | 897 | n/a | 0%; the head dispatch run records 888 of 888 entry points (head coverage by call, not by hook) |
| GLEngine | not built | - | - | UNCOVERED | UNCOVERED |
Entered addresses not in `nm`: GLDriver 7, VA 1 (hook/thunk addresses, not classified).

## Stage 7 (Dec 14, G5 16:35 decisions): criterion 2 status from the repo, criterion 1 PLAN (no new rows classified)

### Criterion 2 - true status per corpus (read-only; difftest NOT run, order to be agreed)
Check: `python3 Tools/userspace/fix_identity_ret.py Userspace/<corpus>/ppc <stock binary> --dry` at f7ee837f -> "0 function(s) would be rewritten" for all six corpora (GLEngine, GLDriver, GA, VA, libGL, libGLProgrammability). So the tool has nothing left to apply anywhere; it has been applied (git log):
| corpus | applied by | what |
|---|---|---|
| GLDriver | 30de3b93/aa04025b (50 parts functions), 02992613 (74 unowned_code, void->int via stock words), 8c61773b (re-applied after the #330 split) | applied |
| VA | aa04025b | 4 functions |
| GLEngine | 02992613 (10), e82eb173/5ac995ac (3 void->int identity functions called through casts: gcc -O2 emitted `trap`, found by the n19 image diff) | applied (COMMENT_DRAFT.md "GLEngine 0" is superseded) |
| libGLProgrammability | 02992613 (unowned_code identity rows) | applied |
| GA, libGL | - | 0 functions match (nothing to rewrite) |
fnfuzz/ctxfuzz "0 new differences" per corpus at f7ee837f: GLDriver, VA, GA, libGL, glprog = this evidence file (Stages 1-6, valid-run rule); GLEngine = **not run on f7ee837f yet** (build and sweep in progress).
difftest pass count: `Tools/difftest/difftest.py` tests single functions of the stock vs rebuilt KEXT (Unicorn, MH_OBJECT kext images); it has no userspace mode (EVIDENCE_flattenif_322.md "difftest"). Last recorded counts: **987 cases, 930 PASS, 57 FAIL** - Nov 6 at c0f3a6da (Tools/difftest/README.md), re-confirmed "same as recorded" Dec 7 (Tests/evidence/live_eval_dec07.md, image set 2593a8cd). Not re-run for f7ee837f. The kext sources are not touched by this branch, so a difftest run would test unchanged code; whether the literal wording needs it is the coordinator's call.

### Criterion 1 - PLAN (counts from the repo; nothing re-classified)
Sources: `evidence_324/other_corpora/SUMMARY.md` (dry-run `fix_r3_returns.py --track`, wt_all19 44f4a8be + v18), `classification_all439.tsv`, `r3_ledger_coverage_v12.tsv`, `EVIDENCE_324_perexit_mutant.md` (class A = every exit ID observed by a differing mutant AND image passed F13 in every ledger; class B = static-sound source set).
Classes: A live-tested, B static-sound, U unclassified. A/B exist ONLY for the glprog functions the tool fixed (47 A + 25 B + 2 not mine = 74 functions in the perexit table); every other row below is U.
| corpus | candidate rows (dry-run) | tool would FIX | SKIP | A | B | U |
|---|---|---|---|---|---|---|
| glprog part_*.c | 443 (tsv); 205 functions carry rr_ (v18 audit); 125 SKIP; remaining 113 not tabulated here | 0 | 125 | 47 | 25 | 125 SKIP + 113 untabulated |
| glprog unowned_code | 11 | 10 | 1 | 0 | 0 | 11 |
| GLDriver parts | 1493 | 997 | 496 | 0 | 0 | 1493 |
| GLDriver unowned_code | 47 | 45 | 2 | 0 | 0 | 47 |
| GLEngine | 2070 | 1544 | 526 | 0 | 0 | 2070 |
| VA | 31 | 25 | 6 | 0 | 0 | 31 |
| GA | 6 | 5 | 1 | 0 | 0 | 6 |
| libGL | 25 | 23 | 2 | 0 | 0 | 25 |
(The tool's FIX column is what it WOULD apply; applying it is a separate agreed step, not done.)

The 125 glprog SKIP rows, joined with classification_all439 (121 rows; 4 rows are not in that file) and ledger coverage (121/125 are in a forced-r3 ledger, v12 table; 4 are not):
| group (caller class / exported / data word / chain) | rows | can be closed by static reading? |
|---|---|---|
| NONE_READ, not exported, no data word, UNUSED (+1 with tail callers) | 12 | **yes**: literal void-by-evidence (no stock caller reads r3, not an exported entry) after a per-row read of the call sites |
| NONE_READ[+TAILCALLERS], exported, UNUSED | 24+9+17+4 = 54 (the last 17+4 also have a data word) | only if the coordinator accepts "exported function's stock r3 shown incidental" from: callers overwrite r3/f1 (static) + no import by the 5 stock binaries (ext_callers.tsv, 0 readers). Static for direct callers; external readers never excluded absolutely |
| NONE_READ(+TAILCALLERS), UNKNOWN chain | 4 | no: chain ends at a function with no direct caller -> needs a run or an indirect-caller argument |
| INDIRECT_ONLY (vtable/table references only) | 36 | no by reading alone: callers are virtual/table call sites; needs a forced-r3 run (ctx/imp ledger, per-exit mutant) or a vtable-slot call-site scan |
| TAILCALLED_ONLY | 14 | static: follow the tail call to the callee's exit (chain), then as above |
| not in classification_all439 | 4 | static only (no ledger row) |
Needs-run total (INDIRECT_ONLY 36 + UNKNOWN 4) = 40; static-closable = 12 outright, up to 54+14 more if the exported-incidental wording is accepted; 4 unlisted rows to classify first. Order proposed: (1) the 12 + 14 by reading, (2) the 54 under the agreed wording, (3) the 40 by run after the GLEngine builds are done. Other corpora: first step is to run `identity_callers.py`-style classification per corpus (SUMMARY.md has the caller classes already; the numbers there: GLEngine INDIRECT_ONLY 1232, NONE_READ 527, TAILCALLED 248; GLDriver parts NONE_READ 786, INDIRECT 240; GLDriver 1 and GLEngine 1 direct-READ rows must be FIXED, not voided). Nothing in the other corpora is classified A or B today.

## Stage 8 (Dec 14 evening): GLEngine whole-image sweep on f7ee837f (head gleng_f7ee837fgh, md5 39c99603...; stock = gleng_fz/GLEngine_stockcopy md5 02f4a285 = md5.txt)
Gates: head 0 `trap`, `nm -u` identical to gleng_n28_fix, image diff vs n28_fix 0 of 3558 functions differ; twin 0 trap, nm -u = head + _dladdr/_open/_write (twin diff vs head not shown). Files: `final_stage/gleng/`.
**First sweep INVALID** (kept as ~/rung3/wi_g324/INVALID_...): the script's STOCK was the installed /System GLEngine = rebuilt image (md5 60213337, 1820196 bytes). Launcher now uses the verified stock copy. Controls (plain27 @0,200): stock vs byte copy 0 DIFF, rotated rebuilt addresses 147 DIFF.
Valid run: plain27a 4 differ, plain27b 0, ctx30 8 differ (summary line == grep -cF 'DIFF '), imp3 still running at 22:50 (7 DIFF lines so far).
- `_glepUnloadRenderers` (ctx30, 24/24, r3 only): stock never sets r3 (returns its incoming r3 on an empty list); rebuilt loads the list head into r3 (returns 0). No stock code reference to 0x55a68; tail-called via _glepPluginDisconnectAll from exported _gliTerminateLibrary. r3 incidental; external readers of the exported entry not excluded.
- 7 st=14 rows alone at FNFUZZ_ALARM_US=30000000: all 7 still differ (stock st=0, rebuilt st=14). `_gleGenerateMipmapData` trial 9 reproduces alone (FNFUZZ_ONE=R:9 FNFUZZ_ONERUN=1, 30 s): rebuilt hangs at 96% CPU inside the system library `glgProcessColor` <- `glgProcessPixels` <- gleGenerateMipmapData+0x3bc (ret 0x292678c, call site 0x11e788); in-process ONE run exits normally. Call-site words: struct passed to glgProcessPixels identical from +0x10 on; words +8/+0xc differ (stock a0a510c0/90a424ac, rebuilt bfffcc20/0): the slots written by glgConvertType (&r1+0x58/+0x5c stock, +0x50/+0x54 rebuilt), contents garbage in both. Rebuilt passes extra register args r7-r10 to glgConvertType.
- **Control: stock vs byte copy on the same 7 rows (24 trials, 3 s alarm): 2 differ**, `_gleImagingUnpackData` t13 and `_gleImagingPackData` t3 with st=14 on the STOCK side. So the timeout also happens in the stock on some trials; the rows are not shown to be a rebuilt-only defect. Cause (which input makes glgProcessPixels loop) NOT established; the uninitialised words +8/+0xc are the only difference seen. No issue filed.

## Stage 9 (Dec 15 ~00:55): GLEngine imp3 on f7ee837f (head gleng_f7ee837fgh; stock gleng_fz/GLEngine_stockcopy md5 02f4a285)
Files `final_stage/gleng/`. imp3 ledger 186 rows (retarget dropped 4 `FUN_` rows). Run 1 (20:38) hung at row 103 `_evaluateImageUnits`: the stock child spun forever in dyld `bindLazySymbol` re-entered from the SIGALRM handler (`on_sig -> report -> dyld stub binding`, #343, harness). Alone (`imp3_103`) it reproduces at stock seed 4260861744 and was killed by PID: **`_evaluateImageUnits` NOT run - not established.** Rows 0-98 of run 1 have DIFF lines (7: `_gliGetVersion`, `_gleInitPipelineProgramState`, `_gleTextureImagePut_Slow`, `_gleClearPipelineProgram`, `_glGenRenderbuffersEXT_Exec`, `_glIsFramebufferEXT_Exec`, `_glUseProgramObjectARB_Exec`) but no summary line (run killed); not re-run, not classified. Rows 100-185 (`imp3_rest`): `86 functions, 17400 trials; 16 differ, 10 uninformative, RESULT: FAIL`, grep -cF 'DIFF ' = 16; only 24/86 reached a stubbed import.
The 16: control stock vs byte copy of the stock on these 16 rows (INTERPOSE, 200 trials, 3 s): **0 differ**. Rerun alone on F344b: **16 differ** (all reproduce; st=0 both sides at the first differing trial, so no st=14 rerun applies).
Classification (first differing trial; nothing beyond it checked - "not established" is the verdict for every row, grouped by what is seen):
* digest equal, r3 differs: `_glUniform4fvARB_Exec` t89 (r3 equal, trace differs), `_glUniform2fvARB_Exec` t21, `_glUniform3ivARB_Exec` t12, `_glUniform1ivARB_Exec` t46, `_glUniformMatrix4fvARB_Exec` t27, `_glGetProgramiv_Exec` t164 (stock r3 00ed1af0 vs 00007a86), `_gleImagingUnpackData` t0 (stock r3 leftover 00ed18b4, rebuilt 0).
* arena digest differs: `_glUniform3fvARB_Exec` t28, `_glUniform4ivARB_Exec` t92, `_glUniformMatrix2fvARB_Exec` t17, `_CopySourceSubImageToTexture` t25, `_gleImagingPackData` t0, `_gleConvolutionFilter1D` t23, `_gleConvolutionFilter2D` t27, `_gleSeparableFilter2D` t0, `_gleGenerateMipmapData` t12.
* The 7 imaging rows call the system `glgProcessPixels` (call sites in part_054.c); the earlier ctx30 st=14 rows on the same functions also time out on the STOCK in the byte-copy control (Stage 8), so the class depends on uninitialised stack words; not shown row by row here.
* Dec 7 `p315b` imp3 had 23 DIFF names including 15 of these 16 (new today: `_glGetProgramiv_Exec`; absent today: `_glUniformMatrix3fvARB_Exec`); not a classification (which stock that run used is not shown). No existing issue/evidence classifies the `_glUniform*ARB_Exec` rows. Stock/rebuilt `_glUniform4fvARB_Exec` prologues compared by eye: same loads/compare structure (stock zero-initialises the 3 out-words at r1+0x40..0x48, the rebuilt at r1+0x38..0x40), no difference found; cause NOT established.
plain27a rows: `_glePreInitTOC` r3 incidental (stock never sets r3; only call site 0x1558 followed by `bl _glePreInitNormalize`); `_glGetHistogramParameterfv_Exec`, `_glGetMinmaxParameterfv_Exec` not established (r3 and arena digest differ); `_glUniformMatrix4fvARB_Comp` expected = deliberate #310 fix (closed, stock 0x30-stride heap overflow), this run's DIFF line not re-verified against it.
`glgConvertType` r7-r10: rebuilt C `Userspace/GLEngine/ppc/part_054.c` lines 1416, 1420, 1697, 1700 pass 8 args (`..., lastLevelThenLevelArg, incomingR8, convertTypeArg7, incomingR10`); stock call sites set r3-r6 only; GLDriver's import record gives 4 args. Whether the system function ignores r7-r10 is not shown.

## Stage 10 (Dec 15 ~01:10): the 16 imp3 DIFF rows were a harness-configuration artefact; glgConvertType 4-arg fix
Files `final_stage/gleng/`.
**Root cause of the 16 rows (proven):** my imp3 runs (Stage 9) did not use the Dec 7 recipe (`Tests/userspace/gleng_imp3_graph.sh`: `FNFUZZ_IMPORT_NARGS=gleng_import_nargs2.tsv`, graph profile). Without the nargs table the interposer treats r3..r10 of every import call as arguments, hashes them and lets the stub write through pointer-looking values.
* `_glUniform4fvARB_Exec` t89 / `_glUniform2fvARB_Exec` t21 (IMPDUMP, both images): the one `ShGetUniformTypeInfo` call differs only in r9 (stock 0, rebuilt a leftover: fffffff3 / 18177d11); arena, r3, digest identical. The C passes 5 arguments (part_026.c:172 etc.), as stock and as `gleng_import_nargs2.tsv` (5).
* `_glUniform3fvARB_Exec` t28: arena differs in ONE word, 0x5001e800 (S=0, R=9); that value is the rebuilt's dead r9 at the same call; hardware watchpoint under gdb-696 (`FNFUZZ_ONE=R:28`): the writer is the harness `stub_common` (pc 0x6794), not GLEngine.
* `_glGetProgramiv_Exec` t164: digest equal; stock returns the `pthread_mutex_unlock` stub result (00ed1af0), rebuilt 00007a86; row is `->v`; dead r8-r10 of the unlock call also differ. r3 incidental (not shown dead for external readers).
* Rerun of the 16 rows alone with the recipe, F344b, alarm 3 s: default profile + nargs table: **0 differ**; graph profile: **1 differ** (`_gleSeparableFilter2D` t175); the stock-vs-byte-copy control with the graph profile also shows **1 differ**, the same row `_gleSeparableFilter2D` t175 (the byte copy faults, st=10, where the stock does not): layout-dependent on the stock itself, cause not established.
**glgConvertType (decompile defect, fixed on branch `g324-gleng-convert-4args`, commit 8998cb83, patch in `final_stage/gleng/`):** 19 call sites in 8 parts (part_003, 009, 013, 014, 027, 041, 044, 054) passed r7-r10 residue as 5th-8th arguments; stock sets r3-r6, nargs record 4. Rewritten to the 4 stock arguments. Image `gleng_8998cb83gc` (md5 not recorded), gates vs head: 0 `trap`, `nm -u` md5 ab6472bb... identical, image diff 9 of 3558 functions differ, exactly the 9 functions containing the 19 sites (`_gleTextureImagePut_Slow` 2, `_glGetTexImage_Exec` 2, `_glGetColorTable_Exec` 2, `_glDrawPixels_Comp` 1, `_glGetCompressedTexImage_Exec` 2, `_CopySourceSubImageToTexture` 2, `_gleImagingUnpackData` 2, `_gleImagingPackData` 2, `_gleGenerateMipmapData` 4). The 7 imaging rows on the fixed image with the recipe: default profile 0 differ, graph profile 1 differ (the same `_gleSeparableFilter2D` t175 as the control). The head image gives the same 0 / 1, so the fix is behaviour-neutral on these rows and does not explain the Stage 9 DIFFs (the nargs table does). The earlier ctx30 st=14 imaging rows (hang in system `glgProcessColor`, stock times out too in the byte-copy control) are not changed by this evidence: cause NOT established.
Full imp3 with the recipe (186 rows, row 99 `_evaluateImageUnits` skipped: hangs F344b #343) started 01:06 (lanes default+nargs and graph); results in the next stage.

## Stage 11 (Dec 15 ~02:35): GLEngine whole-image imp3 with the recipe, controls
Images/inputs: head `gleng_f7ee837fgh` md5 39c996034c0d5a66a9ec40f5aa7c2141 (1820196 bytes); fix image `gleng_8998cb83gc` md5 c833fce06a7911b5ab93918ccd83bd34 (1820164 bytes, branch g324-gleng-convert-4args 8998cb83); stock `~/rung3/gleng_fz/GLEngine_stockcopy` 1295708 bytes md5 02f4a2854a95be1f2853baeb99ae22b3 = `gleng_GLEngine` line of /Library/ATIRadeonX1000-Rebuilt/stock/md5.txt. Harness fnfuzz_F344b, alarm 3 s, TRIALLOG every 20, ulimit 280. Row numbering: `_evaluateImageUnits` is ledger id **103** = 0-based row index **99** of imp3.tsv; the `@0,99` and `@100,86` ranges skip exactly it.
Recipe runs (summary line == `grep -cF 'DIFF '`): default profile + `gleng_import_nargs2.tsv`: rd_a (rows 0-98) 99 functions 19800 trials **1 differ**; rd_b (100-185) 86 functions 17400 trials **0 differ**; graph profile: rg_a **1 differ**, rg_b **2 differ**.
The 4 DIFF rows, each with the stock-vs-byte-copy control on the same 4-row ledger (200 trials, both profiles; `c4_d`: 1 differ, `c4_g`: 1 differ):
| row | profile / first trial | what differs | control | status |
|---|---|---|---|---|
| `_gleClearPipelineProgram` | default, t9 | stock st=0, rebuilt st=10 (fault), digests differ | **control differs on the same row/trial (stock vs byte copy: st=0 vs st=10)** | UNCOVERED: stock is layout-dependent here; rebuilt fault not attributable |
| `_gleSeparableFilter2D` | graph, t175 | stock st=0, rebuilt st=10, digest equal | **control differs on the same row/trial** | UNCOVERED (known layout case) |
| `_glePPParse` | graph, t8 (11/200 trials) | r3, calls (37/37), trace and mask equal; arena digest differs: 8 bytes, 4 words whose low halfwords are S 0x0d40,0d44,0d48,0d4c vs R 0x1320,1324,1328,132c (dump `ar__glePPParse.S/.R` offsets 0xc122-0xc12f) - values that look like image-relative data addresses | control 0 differ | new; **not established** (address-valued words suspected, not shown) |
| `_glLinkProgramARB_Exec` | graph, t2 (14/200) | r3, calls (47/47), trace, mask equal; arena differs in 32 bytes from 0x12d60: stock words 0,4,8,0xc (and the next table the same pattern) vs rebuilt 0x500118e0,e4,e8,ec = rebuilt holds an arena base pointer where stock holds 0 | control 0 differ | new; **not established** (a base pointer present in the rebuilt, 0 in the stock; the producing store was not traced) |
All 16 Stage 9 rows (Uniform*, GetProgramiv, imaging) are 0 differ with the default profile + nargs table (rd_a/rd_b), i.e. a harness-configuration artefact, see Stage 10.

### GLEngine #324 status, criterion by criterion (Dec 15 02:35; "pass" only where a control ran)
* **Criterion 1** (every r3_live_ret_candidate classified): GLEngine rows 2070 (SUMMARY.md dry-run), classified 0 (no A/B); static caller classes only: INDIRECT_ONLY 1232, NONE_READ 527, TAILCALLED 248, 1 row with a direct caller that reads r3 to be FIXED. `_glepUnloadRenderers`, `_glePreInitTOC` (r3-only rows of the sweep) classified r3-incidental. **NOT MET.**
* **Criterion 2** (`fix_identity_ret.py` on GLEngine with fnfuzz/ctxfuzz unchanged, difftest count): tool applied (13 functions, commits 02992613/e82eb173), `--dry` = 0 left. fnfuzz on the head image with controls: plain27a 4 differ, plain27b 0, ctx30 8 differ (7 are st=14/timeout rows, cause not established; `_glepUnloadRenderers` r3-incidental), imp3 recipe rd 1 / rg 3 differ (above). "0 new differences" is NOT shown: the plain27/ctx30 DIFF rows are not all classified (`_glGetHistogramParameterfv_Exec`, `_glGetMinmaxParameterfv_Exec`, `_gleImagingPackData`/`UnpackData`, `_CopySourceSubImageToTexture`, `_gleConvolutionFilter1D/2D`, `_gleSeparableFilter2D`, `_gleGenerateMipmapData` not established; `_glUniformMatrix4fvARB_Comp` expected #310, unverified), and no pre-change fnfuzz baseline of this ledger on this stock exists to compare "new". plain27/ctx30 controls (stock vs byte copy) were NOT run on the full ledgers. difftest: kext-only, last recorded 987/930/57 (Nov 6 / Dec 7), not re-run. **NOT MET / UNCOVERED.**
* **Criterion 3** (COVERAGE=1 image runs the suite with the same outputs): twin image `gleng_75008275gt` built (0 trap, nm -u = head + 3 hook imports); the whole-image sweeps and `COV_FILE` function coverage were NOT run on it. **NOT RUN.**
* Row `_evaluateImageUnits` (id 103): never run (hangs F344b #343 in dyld lazy binding re-entered from the SIGALRM handler). **UNCOVERED.**
* imp3 rows 0-98 and 100-185 on the recipe: run (above); the first imp3 run's 7 DIFF names (Stage 9) were default-profile-without-nargs and are superseded by the recipe run (rd_a: only `_gleClearPipelineProgram`).

## Stage 12 (Dec 15 ~03:15): the not-established GLEngine rows with clean controls
Files `final_stage/gleng/` (`watch2_*.txt`, `hm2*.out`, `um4*.out`, scripts). Harness F344b, graph profile (rows 1-2) / plain27 flags (rows 3-5), hardware watchpoints under gdb-696 (`FNFUZZ_ONE=S|R:trial`).
1. **`_glLinkProgramARB_Exec` graph t2 (control 0 differ): root cause = an UNINITIALISED LOCAL read in the stock as well.** Watch on arena word 0x50012d60: stock - only `___bzero` writes it (0); rebuilt - `PPEmulatorProgramSetupHandlesFromPPStream+812` (`stwx r0,r2,r30`, rebuilt 0x282ea8c) stores `[r1+76]`. Corpus: `Userspace/GLEngine/ppc/part_003.c` ~4338-4344, the `else` branch: `_gleVPGetParameterPtr(glContext,operandDescriptor,operandDescriptorWord2,&handleOffset,componentStride); *(int*)(parameterHandleBank + ...*0x10) = handleOffset;` - `_gleVPGetParameterPtr` returns early (cases 0, 1, 9, 0x11 of `operandDescriptor>>16&0x1f`) WITHOUT writing `*outOffset`, so `handleOffset` is the stale stack word. The stock does the same: 0x254d0 `bl _gleVPGetParameterPtr` (out slot r1+0x54), then `lwz r2,0x54(r1); stwx r2,r28,r0` (0x254d8-0x254e0). Stock slot value 0, rebuilt slot 0x500118e0 (stale arena pointer): frame layout differs (slot r1+0x54 vs r1+0x4c), stale contents differ. Not a rebuilt-only defect; the stock stores garbage into its handle table as well.
2. **`_glePPParse` graph t8 (control 0 differ): the same store.** Watch on 0x5000c120: both images write it from `PPEmulatorProgramSetupHandlesFromPPStream` (stock 0x1d424e4 area `stwx r2,r28,r0`; rebuilt 0x282ea8c): stock value 0x50010d40, rebuilt 0x50011320 - stale arena pointers, the same uninitialised `handleOffset`. The 4 words 0xc122-0xc12f are `handleOffset + componentStride*k` of that value (stored data, not addresses of the image).
3. **`_glGetHistogramParameterfv_Exec` / `_glGetMinmaxParameterfv_Exec` (plain27a t0, 12/12 trials; control hm2_ctl 0 differ):** both images have the same code shape - `bl _glGet*Parameteriv_Exec(r6=&tmp)`, load `tmp`, convert int->float, store to `*p` (stock 0x6a9d8..0x6aa38 / rebuilt 0x78210..0x78284; Minmax identical shape at 0x6aca8 / 0x7829c). gdb at the instruction after the `bl` (Histogram t0): stock slot [r1+0x48] = 0x019025b0, rebuilt slot [r1+0x40] = 0xbfffce70 (a stale stack address): the callee does not write the out-word on this input, both read stale stack, so `*p` (arena digest) and r3 (rebuilt `r3 = slot+0x80000000` = 3fffcca0 in all trials) differ. Uninitialised out-slot in the stock too; not a rebuilt-only defect. The Minmax row was shown by code shape, not slot dump.
4. **`_glUniformMatrix4fvARB_Comp` plain27a t0 (4/12 trials; control 0 differ):** r3 5000a238 vs 5000a2e8 (difference 0xb0), arena digest differs. Expected from #310 (closed: stock records 16-float matrices with a 0x30 stride/allocation, heap overflow; the rebuilt fixes the stride); per-trial mechanism NOT traced, so "consistent with #310, not established".
Rows with clean controls that remain NOT established: none of the above; rows UNCOVERED (control differs): `_gleClearPipelineProgram`, `_gleSeparableFilter2D`; imaging rows `_gleImagingUnpackData/PackData`, `_CopySourceSubImageToTexture`, `_gleConvolutionFilter1D/2D`, `_gleGenerateMipmapData` (ctx30; system `glgProcessColor` loop; no clean control run on them this stage).

### GLEngine criterion 1 PLAN (nothing classified yet)
Rows 2070 (dry-run `fix_r3_returns.py --track`, caller scan by stock words). By caller class (FIX = tool would add r3 tracking, SKIP = needs per-exit modelling): INDIRECT_ONLY 1232 (FIX 1011 / SKIP 221), NONE_READ 527 (165+78 plain, 185+99 with tail callers), TAILCALLED_ONLY 248 (173/75), UNREFERENCED 62 (9/53), READ 1 (FIX). `callers_gleng.p.tsv`: data-referenced (function tables): 1232 + 243 NONE_READ + 284 NONE_READ+TAILCALLERS + 247 TAILCALLED = 2006; with no data word: 62 UNREFERENCED + 1 TAILCALLED_ONLY + 1 READ = 64. The stock exports 17 entry points (so at most 17 rows are exported).
* Static, now (literal wording: "no stock caller reads r3 and it is not an exported entry point"): the 62 UNREFERENCED rows (no caller, no data word) after removing the exported entries - read of the exported list + one disassembly check each; the 1 TAILCALLED_ONLY no-data row; the 1 READ row is the one to FIX, not to void.
* Static with per-row caller disassembly (r3/f1 overwritten): NONE_READ rows WITHOUT a data word: 0 (all 527 are data-referenced) - so none of them closes by caller reading alone; each needs the table consumer argued.
* Needs the table-consumer argument or a run: the 2006 data-referenced rows (1232 INDIRECT_ONLY + 527 NONE_READ + 247 TAILCALLED): the callers are indirect call sites (dispatch tables used through `bctrl`); closing them statically means scanning every stock indirect call site that can reach the table (not done), or per-row forced-r3 runs in the differential suites (the existing plain27/ctx30/imp3 ledgers cover rows, not their r3 against stock's unreferenced leftovers).
* A/B classes (as for glprog: A = per-exit mutants observed, B = static source-set sound) exist for 0 GLEngine rows.
No new sweep or build was started for this stage.

## Stage 13 (Dec 15 ~04:10): GLEngine criterion 1, static rows (no sweep, no build)
Table: `final_stage/gleng/crit1_static.tsv` (script `crit1_static.py`; inputs the stock `GLEngine_stockcopy` md5 02f4a285..., its `otool -tV`, the tool's `callers_gleng.p.tsv`). Per row: branch targets in the stock disassembly equal to the entry, aligned data words (every non-`__text` section) equal to the entry, the instruction before the entry (fall-through), export. Limit of the scan: addresses computed PIC-relative (`addis/addi` from the pic base) are NOT scanned.
**The 17 exported entries** (stock `nm -g`): `_gliAttachDrawable` 0x107ad8, `_gliAttachDrawableWithOptions` 0x1250c, `_gliChoosePixelFormat` 0x29a4, `_gliCopyAttributes` 0x107838, `_gliCreateContext` 0x2d18, `_gliDestroyContext` 0x2f93c, `_gliDestroyPixelFormat` 0x2c00, `_gliDestroyRendererInfo` 0x2bcc, `_gliGetAttribute` 0x1077e4, `_gliGetInteger` 0x2238, `_gliGetVersion` 0x13f4, `_gliInitializeLibrary` 0x13c4, `_gliQueryRendererInfo` 0x2aa8, `_gliSetAttribute` 0x1077f0, `_gliSetInteger` 0x2061c, `_gliSwapBuffers` 0x107ae0, `_gliTerminateLibrary` 0x558f4. None of the 64 rows is one of them.
**Counts (64 rows = 62 UNREFERENCED + 1 TAILCALLED_ONLY no-data + 1 READ):**
* READ `fprStoreLadder_from_f28` 0x87d4 (81 stock call sites, 0 data words): register-save millicode, never writes r3; stock caller e.g. 0x397f4 `bl 0x87d4; or r30,r3,r3` reads its own r3 after the call. Corpus had `void ... { return; }`. **FIX** on branch `g324-gleng-fpr-ladders-r3` (from `g324-gleng-convert-4args`, commit aeaff83f): `int f(arg0){ return arg0; }`, decls.h `extern int`. Not built, not tested (no build ordered); the rebuilt image has no caller of this function (callers' prologues are compiled inline), so the change is neutral to the existing suites by construction, not by a run.
* TAILCALLED_ONLY `fprRestoreMillicodeFromF28` 0x8b68 (46 tail branches, 0 data words): same millicode (restore half; callers `b 0x8b68` return its r3 as their own result): same **FIX**, same commit.
* UNREFERENCED 62: **60 are fragments** - the `_<name>_body` half of a function the earlier pipeline split 4 bytes after its entry (`mfcr r2` / first instruction of the prologue); the stock label at entry-4 falls into the row, the entry stub has no candidate row of its own and **the logical function (stub+body) is data-referenced** in all 60 cases (0 branch refs, 1 data word: dispatch/function tables). Their r3 is the parent's r3. Verdict **NOT CLOSED (not void-by-evidence)**: the literal wording needs "no stock caller reads r3", and the callers are the table consumers (not examined). The other **2** (`_gleFeedbackLines_body` 0xcc204, `_gleSelectLineLoop_body` 0xf3c60) are entered by fall-through from an address with no stock label: **NOT CLOSED**, parent not identified.
* **void-by-evidence: 0 rows.** exported: 0 rows. FIX: 2 rows. NOT CLOSED: 62 rows.
**Gates of `gleng_8998cb83gc` (g324-gleng-convert-4args 8998cb83), in one place** (from Stage 10, files `final_stage/gleng/image_diff_fix_8998cb83gc_vs_head.txt`): md5 c833fce06a7911b5ab93918ccd83bd34 (1820164 bytes); 0 `trap` lines; `nm -u` md5 ab6472bbd7f2b408e8a892d76aea66da = head's; image diff vs head (`image_function_diff.py`): 3558 functions each, 9 differ, exactly the 9 containing the 19 rewritten `_glgConvertType` sites; fnfuzz on the 7 imaging rows with the recipe: default profile 0 differ, graph 1 differ (`_gleSeparableFilter2D` t175, control differs too) = the head's result. The fpr-ladder branch is NOT part of that image.
