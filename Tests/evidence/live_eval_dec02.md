# Live evaluation, Dec 2 2026 (HEAD 9e87623c) - summary

Evidence on the dev machine: `~/g5logs/final_eval/dec02/live/` (manifest.txt, arm logs, GL suite and perf outputs, audit dumps); on the G5: `~/rung3/final_eval`, `~/rung3/live310`.

| Arm | Environment | Loaded-image proof | Interface compare (normal / deep) | GL feature suite |
|---|---|---|---|---|
| STOCK | stock kext + stock userspace | libGL/libGLProgrammability from /System | IDENTICAL / IDENTICAL | 3 of 84 non-zero (accum, pointsprite, texturelod_range: stock behaviour) |
| U | stock kext + rebuilt GLDriver (redirect) + rebuilt libGL/libGLProgrammability (DYLD_LIBRARY_PATH) | dyld_dir images mapped, 111 redirects | IDENTICAL / IDENTICAL | accum, pointsprite, texturelod_range now PASS (intended fixes); 3 other outputs differ only in printed addresses |
| K | rebuilt kext (hot-swap, md5 3b06271a...) + stock userspace | kextstat index 97, stock libs | IDENTICAL / leak-check instance counts only (hot-swap state) | same as STOCK |
| KU | rebuilt kext + rebuilt userspace | kext 97, rebuilt libs, 111 redirects | IDENTICAL / leak-check counts only | same as U |

No panic (panic.log size unchanged at 243419 bytes). The opcode battery's Godot step launched Godot directly from ssh and exits immediately (not counted; Phase 3 uses the Terminal method). Perf: U single pass 2-5 % slower than stock with GLD_REDIRECT_LOG set (known 6-10 % logging cost, #232); interleaved Phase 5 run decides.

Rebuilt GLEngine live (GLD_REDIRECT_MAP): crashes on the first glVertex2f in every program (#311, implicit r8 cursor argument of the runtime-generated vertex functions). `issue310_uniformmatrix4_list_test.c` is valid (stock GLEngine: 0 immediate mismatches, 136 list mismatches); `clipvarray_hash_test.c` is the clipped-draw comparison. Both wait for #311.

## Update Dec 3: rebuilt GLEngine live, boot-installed kext (arm KUG)

Commit eb722bbd (issue #311 fixes). Arm KUG = rebuilt kext installed in /System/Library/Extensions and loaded at boot (md5 3b06271ad2c6cfe88ad582679a0aec05, backup of the stock kext in G5 ~/rung3/backup_dec03_pre_boot_install) + rebuilt GLDriver, libGL, libGLProgrammability and GLEngine (gleng_fix311e) via `phase_arm_g.sh` (GLD_REDIRECT_MAP; `GLD_REDIRECT_LOG` proves both GLEngine and GLDriver were redirected).

| step | result |
|---|---|
| Phase 1 baseline compare, normal | IDENTICAL to baseline/stock_4.1.9_g5_tiger.txt |
| baseline compare, DEEP | IDENTICAL to baseline/stock_4.1.9_g5_tiger_deep.txt (the leak-count absolute difference seen in hot-swapped arms is gone) |
| GL feature suite | 84 programs, 0 non-zero exits (includes the intended accum / pointsprite / texturelod_range fixes) |
| perf_collect 5 runs vs stock_perf | 24 metrics OK, 0 regressions (Draw100Tri+Flush 0.122 vs 0.123 ms, CreateContext 2006 vs 1978 us, open_close within 3%) |
| opcode battery | probes/features/windows done (Godot steps are invalid from ssh: Phase 3 via Terminal .command) |
| #310 replay (GLEngine redirect, hot-swap kext) | PASS 0/576 (stock: 136 mismatches) |
| clipvarray_hash_test | 540 scenarios identical to stock; `_gleExecuteClippedVertexArray` not reached live (TCL path) |

Hot-swap note: the same rebuilt kext hot-swapped (arms K/KU/KUG before the reboot) measured Draw100Tri+Flush 0.202 ms (+64%) and open/close +10-20%; booted from the installed path it matches stock. Kernel performance must not be judged from a hot-swap.
Not yet done: arm UG (stock kext + all rebuilt userspace), Phase 3 Godot, soak, T3, `_gleExecuteClippedVertexArray` dynamic equivalence, remaining #311 audit rows.

## Update Dec 3 (later): arm UG (stock kext + rebuilt GLDriver/GLEngine/libGL/libGLProgrammability)
Stock kext restored with `swap.sh stock` + reboot (installed md5 9c7a9fff, `kextstat` shows the stock 4.1.9). Run `phase_arm_g.sh UG` (R_GE = fix311e image), 07:46-07:51 PST, fresh boot. Loaded-image proof: the redirect log shows GLEngine and GLDriver redirected to the rebuilt images; libGL / libGLProgrammability map from dyld_dir_9e87623c.
| step | result |
|---|---|
| baseline normal / deep | IDENTICAL to baseline |
| GL feature suite | 84 programs, 0 with non-zero exit |
| perf_collect 5 runs vs stock_perf | 24 metrics OK, 0 regressions (Draw100Tri+Flush 123 vs 123 us) |
| opcode battery | probes/features/windows done; Godot game 40 s + editor 15 s ran, exit wait 0-1 s |
Files: `~/g5logs/final_eval/dec02/ugperf/` (report.txt, run log, proofs), G5 `~/rung3/final_eval/rebuiltUG_*`. The G5 now runs the STOCK kext again (rebuilt kext boot-install of Dec 3 reverted by swap.sh stock; the rebuilt kext copy stays in /Library/ATIRadeonX1000-Rebuilt/rebuilt).
