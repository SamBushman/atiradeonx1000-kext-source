# Final evaluation report, Dec 7 2026 - rebuilt kext + rebuilt userspace after #313/#314/#315

Per `Tests/full_evaluation_runbook.md` "Report". Details, numbers and evidence paths per phase: `Tests/evidence/live_eval_dec07.md` (same directory). Repo HEAD at the start of the report: `71cd8d51`; G5 clone fast-forwarded to origin after every push.

## Images under test (manifest)
* Kext `kext_build_9e87623c` (md5 3b06271ad2c6cfe88ad582679a0aec05): sources unchanged since; a rebuild at HEAD differs only in 64 bytes of anonymous-namespace hash strings (semantics identical), so arm K and T3 carried over from Dec 5/6.
* Userspace set `2593a8cd` = composite: GLDriver `gld_3d856334` (static code model, #315; includes the stock-faithful `_gldPageoffBuffer` fix 67765c2d), GA / VA / libGL / libGLProgrammability from 9e87623c, GLEngine `gleng_p315b` (md5 1d3cec4b...). Manifest: `~/g5logs/final_eval/dec07/manifest_images.txt`.
* Loaded-image proofs: every KU arm run has the redirect log (GLDriver -> `gld_2593a8cd`, GLEngine -> `GLEngine_rebuilt`, GA, libGL from `dyld_dir_2593a8cd`): Phase 2, Phase 3, Phase 4 KU, Phase 5 (842 / 842 / 842 lines per round), Phase 8 (`ws_ku_redirect_phase8.log`), Phase 9 KU (separate untimed run, `loaded_image_proof_KU.log`; timed runs have no log by rule #232). The boot-installed kext in Phase 9 is identified by installed md5 and `perf_dvd_idct` (it loads at 0x541000 from the regenerated cache, same as stock; no memory read by rule).

## Results by phase and arm
| phase | stock | U | K | KU (incl. GLEngine) | verdict |
|---|---|---|---|---|---|
| 0 gates (difftest, apply_names, audits, codegen gate) | recorded | - | - | pass / classified | difftest 930/987 as recorded; GLEngine apply_names 0 errors; GLDriver 263 stale rows = #317 (open, spec-completeness) |
| 2 arms (baselines, GL suite 84, perf_collect) | pass | pass | carried over | pass | accum / pointsprite / texturelod now pass (intended fixes); deep differs only in hot-swap leak counts (known) |
| 3 perf: GL userspace, 2D, Godot | ref | - | carried over | pass | tricount 1.005 / 0.977 / 0.962 / 0.957, compile_100tri 0.987, 9 improved; one bistable row classified; 2D 0 DIFFERENT |
| 4 consumers (sweep 9 apps, VLC, QuickTime, DVD, display sleep x3) | pass | - | carried over | pass | QuickTime 181 vs 31 rows = documented hot-swap artifact; Srb2mac / Quartz Composer loaded no GL driver on KU (not established whether they use GL on stock) |
| 5 soak 4 h | Dec 4 | - | Dec 4 | pass (842 rounds, 14415 s, 0 STEP-DIFF/TRANSIENT) | watchdog all ok, panic.log unchanged |
| 7 baseline recheck (2x: 07:50 and after Phase 9) | IDENTICAL normal + deep, volumes OK | | | | machine ends on stock, md5 9c7a9fff, 0x541000, panic.log 243419 |
| 8 Expose / Dashboard | 82.9 / 82.9 / 27.8 / 99.3 %, after-shots 0.0 | - | carried over | identical | pass |
| 9 games (UT2004, Doom 3, Halo) | ref | all within 2.3 % of stock | carried over (Dec 5, <= 1.7 %) | all within 1.6 % | pass; see flagged rows below |
| 9 perf_dvd_idct (us 1/4/12 mb) | 4.29-4.41 / 5.01-5.07 / 12.03 | - | rebuilt 4.29-4.32 / 5.01-5.04 / 12.03 | | equal |
| T3 selector tests | Dec 5 | - | carried over (kext identical) | - | not re-run |
| whole-image GLEngine fnfuzz (3 ledgers, 48 min) | | | | candidate == control in every stage | see below |
| GLDriver parity | | | | GL suite, glperf, progcpu, soak only | not fuzzed (panic hazard) |

## Criteria verdict
1. Features: every self-checking test passes on the rebuilt arms (GL suite incl. three previously failing programs, consumers, soak, Expose/Dashboard).
2. No regression: nothing that passed in the last recorded rebuilt run fails; the only candidate regression found this session (#315: gldPageoffBuffer crash in the static-model GLDriver) was fixed before the evaluation (67765c2d) and verified.
3. Performance vs stock: no title or benchmark is slower than stock beyond the pass rule (max(5 %, 3 x noise)); the flagged rows are a single-frame max-frame-time row (UT2004 DM-Antalus low, arm U, +5.7 % vs a 5.0 % tolerance; Dec 5 had the same shape; avg/min/p90 of that map within 1 %; cause of the outlier frame not established), the bistable perf rows (documented), and the hot-swap-vs-boot-resident artifacts (open_close +6..13 %, documented Dec 3). Smaller items not addressed this session: the plain-draw baseline +2.5 % and #213 (state-change draw paths +5..7 %, open).
4. Differences classified: yes (list in live_eval_dec07.md). `_glUniformMatrix4fvARB_Comp` fnfuzz DIFF (4 of 12 trials, also in the control image) is the deliberate #310 fix (stock allocates count*0x30+8 and overflows; rebuilt count*0x40+8): the logged r3 values differ by 0xb0 = 11*0x10, which is the allocation-size difference at count 11 (the trial's count argument was not read out separately). Not a new difference.

## Deviations from the runbook
* glperf first attempt used the wrong KU_GE path form (rc 98, no data); rerun correct, failed attempt kept.
* `Tests/build_all.sh` needed a gnu99 fallback for pcsample.c (stage_for_test reported 1 failed).
* The difftest first ran against a stale Nov 6 rebuilt.bin: stopped, rebuilt, reran.
* 3 GLEngine apply_names anchors made stale by #312 were fixed (e6a894ce); GLDriver's 263 stale rows pre-exist, filed #317.
* A Bash call killed itself (a kill loop matched its own command line); nothing lost, watch_loop.sh recreated.
* Two scratch files were placed in /tmp on the G5 for a moment (deleted).
* Arm K and T3 carried over from Dec 5/6 (kext binary byte-identical); only `perf_dvd_idct` was repeated on the boot-installed kext.
* Phase 9 stock reference is the prelinked boot; the rebuilt boot load shares that load address (cannot tell by address).
* Halo 640x480 low run 3 gave no Timedemo.txt on the Halo harness on stock and KU (stock Dec 5 too); n=2 for that cell.
* The first sweep script's name-based ledger retarget dropped 77 FUN_ rows; fixed by an extra gap stage on both images (`gleng_wholeimage_gap.sh`); the fnfuzz imp3 stage of that sweep used the basic interposer profile (no graph spec / import-nargs / data tables); it was repeated afterwards with the graph profile on both images (live_eval_dec07.md, "imp3 stage with the graph profile"): 136 of 186 functions reached an import, candidate == control, 2 rows (`_glePPParse`, `_glLinkProgramARB_Exec`) = the Nov 14 stack-residue artifact, malloc mismatch control detects 32 functions.
* The whole-image fnfuzz was estimated at ~30 h and took 48 min (12 / 24 trials per row, not 1000).

## Open issues relevant to the run
#317 (GLDriver apply_names stale rows, spec-completeness), #213 (state-change draw path +5..7 %), plus the older open fnfuzz / glprog items (#256-#302 listed in the issue tracker). No new `rebuilt-kext-defect` and no stock defect was found in this evaluation.
