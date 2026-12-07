# Re-evaluation of the rebuilt userspace after #313/#314/#315 (Dec 7 2026) - status

Image set `2593a8cd` (composite, `make_image_set.sh 2593a8cd 9e87623c gld=3d856334`): GLDriver `gld_3d856334` (md5 ec49e630...), GLEngine `gleng_p315b` (md5 1d3cec4b..., added through `GLD_REDIRECT_MAP` / `R_GE` / `KU_GE`), GA / VA / libGL / libGLProgrammability unchanged from 9e87623c. Kext `kext_build_9e87623c` (md5 3b06271a): the kext sources did not change since; a rebuild at HEAD differs only in 64 bytes of compiler-generated anonymous-namespace hash strings, so the K arm and T3 results of Dec 5 carry over. Tree `src_2593a8cd` (276 test programs built, 0 failed). Evidence: `~/g5logs/final_eval/dec07`. Both GLDriver and GLEngine were built with the static code model (#315).

## Phase 0 gates
difftest 987 cases, 930 PASS, 57 FAIL (same as recorded); `apply_names --check` GLEngine 0 errors after e6a894ce (3 anchors made stale by #312), GLDriver 263 errors identical at 9e87623c (#317); `lost_return_audit` GLDriver and GLEngine 0; `indirect_contract_compare --gate 0x4858,0x485c` 0 rows; width audit GLDriver 43 flagged vs 32 for the previous image: the 11 new rows have identical byte/half counts to the previous image and only fewer word accesses (the non-lazy-pointer loads are gone), no new narrowing; `codegen_gate.sh` 0 non-lazy pointers in both images (also after a second independent rebuild).

## Phase 2 arms (same boot, `phase2_arm.sh STOCK|U|KU`, TAG=_dec07)
Baseline normal IDENTICAL on all arms; deep IDENTICAL on STOCK and U, KU differs only in the hot-swap leak-check instance counts (known). Loaded-image proof: GLDriver gld_2593a8cd and GLEngine gleng_p315b redirected, libGL from dyld_dir_2593a8cd. GL suite (84 programs): U and KU identical to each other; against stock accum / pointsprite / texturelod_range now pass (intended fixes), the other differing outputs are printed addresses only (cgl_probe, pbo, vertexblend). perf_collect: U 24/24 OK; KU vs boot-resident stock open_close.2d 1.13 and open_close.dvd 1.06 = the known hot-swap load-mechanism artifact (Dec 3, `live_eval_dec02.md`: hot-swapped stock shows the same, like for like 24 OK; interleaved Phase 3 is hot-swap on both sides).

## Phase 3 (arm KUG, hot-swap A B A B, from a fresh stock boot)
* Godot game, flushes per 90 s, stock / rebuilt: 10395 / 10677, 10708 / 10782, 10756 / 10720 (equal, no crash, no timeout).
* 2D compositing and WindowServer gestures (3 runs x 4 visits, 200 ticks): 180 metrics, 123 EQUIVALENT, 47 INCONCLUSIVE, 10 ZERO, 0 DIFFERENT.
* GL userspace perf (3 visits): compile_100tri 0.987, tricount 100/1000/5000/20000 = 1.005 / 0.977 / 0.962 / 0.957, program.alternate_x10 1.024 (NOISY row, both bistable modes appear), 9 IMPROVED (teximage2d x0.5, copypixels, blendfunc), 33 OK. One REGRESSION row, `gl.lighting.onelight` 40.08 vs 124.63 us: a bistable row (perf_bistable_dec03.md); the per-run medians are 124.18-124.66 us on the stock side and 124.84-124.96 us on the rebuilt side (+0.2 %), the compared figure is the low mode quantile of a bimodal distribution. No rc != 0 in the driver log.
* Deviation: the first glperf attempt (`glperf_KUG_FAILED_wrong_KU_GE_path`) had the GLEngine path passed in the wrong form (the script prepends `$HOME/rung3/`); the rebuilt programs died at load (rc 98), no data was produced; rerun with the correct path.

## Phase 4 (`phase4_fresh_boots.sh`, sides boot and KU, each from a fresh boot; K side carries over from Dec 5/6, kext identical)
Evidence `~/g5logs/final_eval/dec07/phase4/{boot,KU}`, 01:54-02:55 Dec 7. Ends on stock (reboot); `panic.log` 243419 B unchanged on both sides, kext count 1.
| | boot | KU |
|---|---|---|
| sweep (9 apps) | 9/9, crash logs unchanged | 9/9, crash logs unchanged |
| VLC recorder rows | 5119 | 5151 |
| QuickTime rows | 181 | 31 |
| display sleep x3 | harness rc 0 | harness rc 0 |
| DVD (generated disc) | overlay 00:00:05.506 / frame 165 (fullscreen), disc ends as before (#234) | overlay 00:00:06.707 / frame 201 (windowed, `side_launch`), same end state |
* KU loaded-image proof: WindowServer `ws_redirect_after.log` shows GA (`us_2593a8cd`), GLDriver (`gld_2593a8cd`) and GLEngine (`gleng_p315b`) redirected (at the early check after the unstick only GA, GL loads later: same as Dec 6); per-app `redirect.log`: GLEngine + GLDriver redirected for Aquaria, Godot, Half-Life, Marathon, Motion, UT2004, VVVVVV.
* QuickTime 181 vs 31: the documented hot-swap artifact (Dec 6: hot-swapped stock control also 31).
* Srb2mac and Quartz Composer again loaded no GL driver on KU (0 redirects, 7-9 passthroughs; rebuilt libGL mapped). The Srb2mac screenshots of both sides show the same software-looking intro frame; so these two apps did not exercise the rebuilt GL stack. Whether they load the GL driver on the stock boot was not measured (no redirect log there): not established.
* Half-Life still alive after its quit step on KU (same as Dec 6; not a difference established).

## Not done / limits
GLDriver parity beyond the GL suite, glperf, progcpu and the soak is not fuzzed (live GLDriver fuzzing has panicked this G5). Arm K (rebuilt kext + stock userspace) was carried over from Dec 5/6 (kext binary byte-identical, md5 3b06271a); T3 carried over for the same reason. Everything else of the plan is done and recorded below.

## Phase 5 - soak, KUG arm (Dec 7, 03:23-07:24 PST)
Rebuilt kext (hot-swapped, 0x6a8a5000) + image set 2593a8cd + GLEngine gleng_p315b via redirect. 842 rounds, 14415 s, 0 STEP-DIFF/TRANSIENT, transients_recovered=0.
Redirect proof: 842 perf_baseline rounds = 842 GLEngine_rebuilt lines = 842 gld_2593a8cd lines. Watchdog 473 samples all ok, kext address constant, panic.log constant 243419, display 1920x1080 at start and end, hwup down_samples=0.
Evidence: `Tests/evidence/dec07_soak_KUG/` (redirect log 733 KB kept in ~/g5logs/final_eval/dec07/soak_KUG). **PASS.**

## Phase 8 - Expose/Dashboard (Dec 7, 07:36-07:45 PST)
`Tools/expose_dashboard_test.sh`, change fraction vs the pre-action shot (4-px grid, channel-sum diff > 48).
* boot (fresh stock boot, kext 0x541000): Expose all 82.9 %, Expose app 82.9 %, show desktop 27.8 %, Dashboard 99.3 %; every after-shot and the 3x cycles shot 0.0 %.
* KU (same boot, kext_build_9e87623c hot-swapped at 0x6a312000 + unstick, WindowServer restarted with GA + GLDriver gld_2593a8cd + GLEngine_rebuilt, proven in the redirect log): 82.9 / 82.9 / 27.8 / 99.3 %, every after-shot 0.0 %.
* panic.log 243419 bytes unchanged, display 1920x1080, WindowServer alive. Identical to boot and to Dec 2 / Dec 6. **PASS.**
Files: `Tests/evidence/dec07_phase8/` (screenshots in ~/g5logs/final_eval/dec07/phase8).

## Phase 7 - harness recheck on a fresh stock boot (Dec 7 07:50 PST)
After the Phase 5/8 hot-swaps and reboots: `compare_to_baseline.sh` IDENTICAL (stock_4.1.9_g5_tiger.txt) and `DEEP=1` IDENTICAL (stock_4.1.9_g5_tiger_deep.txt); Tiger HD `diskutil verifyVolume /` OK; Test HD `fsck_hfs -n -f /dev/rdisk2s3` OK; kextstat 0x541000, installed md5 9c7a9fff, panic.log 243419 bytes unchanged. **PASS.** Evidence `~/g5logs/final_eval/dec07/phase7/`.

## Phase 9 step 1 - real games on the fresh stock boot: stock vs arm U (Dec 7 08:04-09:38 PST)
Arm U = stock kext (0x541000 throughout) + rebuilt userspace image set 2593a8cd incl. the p315b GLEngine (`ut_env_2593a8cd`, no redirect log). Watchdog 30 s: all ok, panic.log 243419 unchanged. Reports: `Tests/evidence/dec07_games/report_stock_vs_U.txt`; raw in `~/g5logs/final_eval/dec07/games/`.
* UT2004 avg fps (stock -> U): DM-Antalus high 73.19 -> 72.45 (-1.0 %), low 87.43 -> 86.71 (-0.8 %), ONS-Torlan high 65.74 -> 64.98 (-1.2 %), low 68.72 -> 68.16 (-0.8 %); min/p90 all OK or NOISY.
* Doom 3 demo1 fps: 1024x768 high 33.97 -> 33.20 (-2.3 %), low 34.20 -> 33.80 (-1.2 %); 1920x1080 high 31.27 -> 31.17, low 31.60 -> 31.53. REGRESSIONS 0.
* Halo avg fps (3 runs): 800x600 high stock 87.21 / 92.00 / 92.39, U 91.68 / 92.61 / 92.30; 640x480 low stock 123.00 / 122.56 / 123.91, U 122.00 / 122.28 / 121.79 (-1.2 %). Stock 640x480 low run 3 produced no Timedemo.txt after 600 s on the Halo harness (same step as Dec 5, a harness artifact; n=2 for that cell on stock); the U side completed 3/3.
* **One report row flagged REGRESSION: UT2004 DM-Antalus low `stall`** (the single worst frame of 1801: stock 63.4/63.3/64.3 ms, U 69.4/65.3/67.2 ms, +5.7 % vs the 5.0 % tolerance). Not a defect finding: the same row is stock 61.7-64.8 vs U 69.4/63.3/66.3 on Dec 5 (same shape), the avg, min and p90 rows of that map are within 1 %, the second/third worst frames are within 3 %. One outlier frame per 60 s run; the cause of the outlier (first-use cost or noise) is not established.

## Phase 9 step 2 - boot-time install, perf_dvd_idct and arm KU games (Dec 7 09:56-11:00 PST)
User authorised the boot-time install on Dec 7 07:57 ("Do both"). Backup of the stock binary, Info.plist, Extensions.mkext, Extensions.kextcache and kernelcache first (`~/rung3/bootinstall_backup_dec07`, copy `~/g5logs/final_eval/dec07/phase9_backup`, md5 in `Tests/evidence/dec07_phase9/backup_md5.txt`); then ONLY the binary of kext 9e87623c (md5 3b06271ad2c6cfe88ad582679a0aec05) into the stock bundle, `touch /System/Library/Extensions`, reboot (kextd loaded it at 0x6b331000, installed md5 verified, panic.log 243419), second reboot (loaded from the regenerated cache at 0x541000, size 0x4f000). As on Dec 5 the load address does not distinguish the two kexts; the image is established by the installed md5 (not by a memory read).
* `perf_dvd_idct 2000 12` medians (us, 1 / 4 / 12 mb, 3 runs): stock (prelinked boot, same day) 4.29-4.41 / 5.01-5.07 / 12.03; rebuilt boot-installed 4.29-4.32 / 5.01-5.04 / 12.03. All RESULT: PASS. Equal.
* Arm KU games: kext boot-installed + `ku_env.sh on` (NOLOG=1, R_GE) so WindowServer and the games run rebuilt GA/GLDriver/GLEngine/libGL; `ut_env_2593a8cd` for the games. Loaded-image proof (separate untimed `gl_holder` run with the redirect log, `Tests/evidence/dec07_games/loaded_image_proof_KU.log`): GLDriver -> gld_2593a8cd, GLEngine -> gleng_p315b `GLEngine_rebuilt`. Watchdog all ok, panic.log 243419 throughout.
* UT2004 avg fps stock -> KU: DM-Antalus high 73.19 -> 72.74 (-0.6 %), low 87.43 -> 86.51 (-1.0 %), ONS-Torlan high 65.74 -> 65.16 (-0.9 %), low 68.72 -> 68.22 (-0.7 %); REGRESSIONS 0 (all rows OK or NOISY).
* Doom 3 demo1 fps: 1024x768 high 33.97 -> 33.50 (-1.4 %), low 34.20 -> 33.67 (-1.6 %), 1920x1080 high 31.27 -> 31.00 (-0.9 %), low 31.60 -> 31.50 (-0.3 %); REGRESSIONS 0. Screenshots of stock and KU show the same scene, correctly rendered.
* Halo avg fps: 800x600 high KU 87.49 / 92.39 / 91.92 (stock 87.21 / 92.00 / 92.39); 640x480 low KU 123.04 / 121.80 (stock 123.00 / 122.56 / 123.91). KU low run 3: the harness logged "NO Timedemo.txt after 600 s" (same harness slot that failed on stock this session and on Dec 5), a result file exists in the evidence dir but is not counted; n=2.
* Arm K (rebuilt kext + stock userspace) is not re-run: the kext binary is byte-identical (md5 3b06271a) to the one measured on Dec 5 (no title slower than 1.7 % there); only perf_dvd_idct was repeated on it.
* Verdict Phase 9: pass for arms U and KU (rebuilt GLEngine p315b included): no title slower than stock by more than 2.3 %, no crash, hang or panic. The one flagged UT2004 row (DM-Antalus low max-frame "stall" on arm U) is classified in the step 1 section.

## Phase 9 restore and Phase 7 recheck (Dec 7 11:06-11:25 PST)
Restore as separate commands: `ku_env.sh off`; stock binary (md5 9c7a9fff...) and `kernelcache.86C01707` (79a135ea...) copied back via /tmp, root:wheel 644; `Extensions.mkext` (492e7401...) and `Extensions.kextcache` (ff578025...) were never changed by the install and already equal the backup; `touch /System/Library/Extensions`; reboot 1 (stock loaded by kextd at 0x6b331000), reboot 2 (prelinked stock at 0x541000, size 0x4f000). Installed md5 9c7a9fff5ee767ed5280e58d55df92cd, panic.log 243419 B (Nov 13) unchanged.
`compare_to_baseline.sh` IDENTICAL, `DEEP=1` IDENTICAL, Tiger HD `diskutil verifyVolume` OK, Test HD `fsck_hfs -n -f` OK (`~/g5logs/final_eval/dec07/phase7b/`). **The G5 ends the Phase 9 window on stock.**

## Whole-image GLEngine fnfuzz, candidate gleng_p315b vs control gleng_g313d (Dec 7 11:29-12:17 PST)
Script `Tests/userspace/gleng_wholeimage_sweep.sh` (+ `gleng_wholeimage_gap.sh`), harness `fnfuzz_gs85`, ledgers `gl1ec1_{plain27,ctx30,imp3}_n25.tsv` retargeted to each image's `nm` by name, stock vs image, one parent per image, both images run side by side, G5 on stock throughout (watchdog all ok, panic.log 243419, no G5 crash). Control = gleng_g313d, the last image verified before the static code model (#315). Flags: plain27 in two halves, 12 trials, `FNFUZZ_LISTCTX=1 FNFUZZ_FLOATARGS=1`; ctx30 24 trials, same flags; imp3 200 trials `FNFUZZ_INTERPOSE=1`. The whole sweep took 48 minutes, not the ~30 h I had estimated (the estimate assumed 1000 trials per row).
Retargeting by name dropped 77 ledger rows (plain27 19, ctx30 54, imp3 4; 72 distinct functions): internal functions the ledgers name `FUN_xxxxxxxx`, renamed by the naming rounds (`names_funcs_*.tsv`). `gleng_wholeimage_gap.sh` appends alias entries (old name -> address of the new name) to the nm and fuzzes exactly those rows (same flags), so every ledger row of both images is covered.
| stage | functions / trials | candidate p315b | control g313d |
|---|---|---|---|
| plain27 half a | 1337 / 16044 | 4 differ, 116 uninformative | 4 differ, 116 uninformative |
| plain27 half b | 1317 / 16008 | 0 differ, 174 uninformative | 0 differ, 174 uninformative |
| ctx30 | 561 / 13560 | 6 differ, 155 uninformative | 6 differ, 155 uninformative |
| imp3 | 186 / 37400 | 23 differ, 21 uninformative | 23 differ, 21 uninformative |
| gap plain27 | 19 / 228 | 0 differ, 5 uninformative | 0 differ, 5 uninformative |
| gap ctx30 | 54 / 1296 | 0 differ, 5 uninformative | 0 differ, 5 uninformative |
| gap imp3 | 4 / 800 | 0 differ | 0 differ |
In every stage the DIFF rows (function name AND trials-differing count) are identical between the candidate and the control, nothing is nondeterministic in the stock. So the static code model and the other changes since g313d (#313 reverted tail-call variants, #315 gldPageoffBuffer, naming) change no result this harness can see. DIFF names: plain27a `_glePreInitTOC`, `_glGetHistogramParameterfv_Exec`, `_glGetMinmaxParameterfv_Exec` (the r3 leftovers of EVIDENCE_fnfuzz.md sections 1-9, previously classified) and `_glUniformMatrix4fvARB_Comp` (4 of 12 trials; present in the control. It is the deliberate #310 fix recorded in EVIDENCE_naming.md: stock allocates count*0x30+8 and overflows, rebuilt count*0x40+8. The logged r3 values differ by 0xb0 = 11*0x10, the allocation-size difference at count 11; the trial's count argument was not read out separately); ctx30 `_glepUnloadRenderers`, `_gleImagingUnpackData`, `_gleImagingPackData`, `_gleConvolutionFilter1D`, `_gleConvolutionFilter2D`, `_gleSeparableFilter2D` (imaging pack/unpack stack-residue artifacts of EVIDENCE_fnfuzz.md sections 6-8, plus `_glepUnloadRenderers` r3).
Limits: (1) the imp3 stage used the basic interposer profile without the Nov 12 graph spec, `gleng_import_nargs2.tsv` and regenerated `data_addrs` (those need per-image data address tables), so its 23 DIFF rows (identical in both images) are a weaker result than the Nov 12 graph-profile run (0 differ) and are used here only for the candidate-vs-control comparison; (2) the control comparison proves "no change relative to g313d", and g313d's own parity to stock rests on the earlier recorded sweeps (EVIDENCE_fnfuzz.md); (3) 12 / 24 trials per row (the regression-set settings), not 1000; (4) GLDriver not fuzzed. Evidence: `Tests/evidence/dec07_wholeimage/`, raw `~/g5logs/final_eval/dec07/wholeimage/`.
