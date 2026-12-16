# PERF_PLAN: performance and real-workload stability of the head userspace set (PLAN ONLY, nothing here has been run)

Fork G, Dec 15 2026 (22:xx). For the user to agree before any G5 time is spent. Written from the existing harnesses in `Tests/`, `Tools/` and `Tests/gamefps/`; every "exists" below was checked in the tree.
Hour figures are **estimates of G5 wall-clock time** (machine exclusively ours), taken from the earlier runs where one exists (`Tests/full_evaluation_runbook.md`: "about 20-30 min per title per arm", soak 4 h) and marked `est` where it is a guess. They exclude offline development time (stated separately).

## 0. Definitions and sets compared

| Name | What | How it is put in place | Verified by |
|---|---|---|---|
| `stock` | Apple userspace (GLDriver, GLEngine, GA, VA, libGL, libGLProgrammability) + stock kext 9c7a9fff | `sudo sh ~/g5logs/dev15/swap_us.sh stock` (files from `/Library/ATIRadeonX1000-Rebuilt/stock`) | md5 of all six files against the stock list |
| `gl2` | the installed rebuilt set: GLDriver e949dab5..., GLEngine 60213337... | `swap_us.sh gl2` | md5 each time |
| `head` | the final candidate set: GLDriver bb5744bd, GA 82bb0231, VA 76ef8913, glprog db55ce75, libGL 6b3df3d6, GLEngine 39c99603 (or its successor image, see section 4) | `sh ~/rung3/swap_head/swap_head.sh head` | md5 each time |

The kext is the stock kext in all three sets, so a side change is a userspace file swap, not a kext hot swap (the #179/#190 hot-swap panics concern the kext). Rules that apply to every item:

1. **Rollback to gl2 after every block**, then verify all six md5s (`swap_us.sh gl2`; rollback recipe `sudo sh swap_us.sh gl2`). A block that cannot show the md5 line is void.
2. **A swap is not proof the process used the swapped image.** The first KU soak ran its GL workload on the stock GLDriver because the environment was not inherited. Every timing/stability process therefore records the image it loaded (`vmmap`/`lsof` of the GLDriver and GLEngine paths, or the `gld_redirect` log count == number of processes), and a side whose loaded-image line is missing is void.
3. **No GL work and no matrix run in parallel with a swap**, and no two measurement items at the same time.
4. Evidence lives in the repo or `~/rung3` / `~/g5logs/<session>` (never `/tmp`); every run writes `OUTDIR/<set>/run<k>.txt`, the md5 line, `uptime`, `top -l 1` (idle %), and `kextstat | grep ATI`.

## 1. Machine state required (precheck, abort if any fails)

- G5 idle: **no other fork's job running** (today F's in-process glprog runs saturate the CPU: this plan cannot start until they are over), `top -l 1` CPU idle >= 90 %, `ps auxww | egrep -i "fnfuzz|godot|soak|crashdump|gdb"` empty (a `Z` crashdump zombie is normal), user process count < 150, `ulimit -u 280` in every script.
- **Fresh boot** before a game block (Halo's 2-day-uptime baseline was 27 % slower with a 22 s stall: `G5_game_benchmark_renamed_2026-11-02.md`). Uptime < 1 day at the start of any timing block, recorded.
- Display 1920x1080@60 (the shared 4K monitor can re-handshake to 3840x2160@30 and invalidate a run: check `hwup_sampler`/`system_profiler` at the start and end of every run; a flapped run is repeated, not kept). No Spotlight/indexing activity (`ps` for mds/mdimport), nothing in the Dock/Finder that polls, screen saver and display sleep off for the block.
- `stability_watch.sh -d <longer than the block>` running on the dev machine (it stops after 3600 s by default), `kdpd` armed (section 6), `/Library/Logs/panic.log` size+md5 recorded before.
- **Reboot checklist** (applies to every reboot below, from `feedback_g5_reboot_wait_check` and the runbook): send the reboot as its own step; ping first; one poll-until-ready loop (ssh answers AND Finder AND Dock up, 25 min cap; a G5 reboot takes up to ~10 min, SonnetSATA init), poll every ~30 s; no "hung" claim and no power-cycle request on a single failed probe or before ~15 min of silence; after the reboot check `kextstat`, md5 set, uptime format (BSD flips "NN mins" to "H:MM" at 60 min: do not regex only minutes), restart the dev-machine watchdog (it dies with the reboot: use the restart loop), display mode, clean panic.log diff. Authorisation: the standing G5 reboot authorisation is session-scoped (the user said sole user, reboot as needed).

## A. PERFORMANCE: head vs stock and vs gl2, loss < 5 %

### A.0 Statistic and pass rule (applies to every workload)
- **Runs:** >= 10 measured runs per set per metric (3 warm-up runs per visit discarded), interleaved **ABBA / A B C A B C** across the three sets (not 10 of one then 10 of the next) so drift hits all sets equally; order randomised per round and logged.
- **Reported:** median, min, max, IQR and the relative spread (IQR/median). Mean only as a cross-check.
- **Noise control first:** every workload also gets an **A/A control** (gl2 vs gl2 again after a swap round trip, and stock vs stock-copy where a copy exists) so the noise floor of that workload is a measured number. If the A/A median differs by more than 2.5 % or the spread is > 5 %, the workload needs more runs (20) or a quieter state before it can show a 5 % claim.
- **Pass per metric:** `head_median` within 5 % of the reference median in the bad direction (fps: head >= 0.95 x ref; time/latency: head <= 1.05 x ref), for **both** references (stock and gl2), AND the loss is larger than the A/A noise before it is called a loss (a loss under the noise is reported as "not resolved", not "pass"). Anything between 3 % and 5 % is flagged and rerun with 20 runs.
- Frame-based metrics also record p10 frame time and max stall (a fast average with a long stall is a fail), and each game saves one screenshot at a fixed frame, compared with `Tests/gamefps/pngpix.py` against stock (a fast wrong frame is not a pass).
- Output reports via `Tools/perf_compare.py` and `Tools/game_fps_report.py` (existing) plus a new `Tools/perf_three_way.py` (offline, writes the per-workload table with stock / gl2 / head medians, spreads, ratios and the A/A line).

### A.1 Workloads, what is measured, cost

| # | Workload | Exists? | Measured | Runs | G5 cost (est) |
|---|---|---|---|---|---|
| P1 | `Tests/userspace/perf_gl_*` five programs (features, pipeline, scale, statechange, upload) via `Tools/perf_gl_userspace_compare.sh` (needs a 3-set variant: offline edit) | exists (2 sets) | METRIC lines per program (draw calls/s, state changes/s, texture upload MB/s, scale, features) | 10 visits x 3 sets + A/A visits (3) | 10 x 4 x ~8 min = **5.5 h** |
| P2 | New GL microbenchmarks: **shader compile+link time** (glCompileShader/glLinkProgram of 5 shaders of growing size, 200 iterations), **readback** (glReadPixels 64x64, 512x512, 1920x1080, RGBA/BGRA), **ARB program load** (glProgramStringARB), **display-list compile+call** (the GLEngine parts changed in head) | to write (offline, ~1 day); `Tests/gl/npot_upload_bench.c` is a pattern | median per iteration, per size | 10 visits x 3 sets | 10 x 3 x ~4 min = **2 h** |
| P3 | **D16 lookup cost** (see A.2) | test exists: `Tests/userspace/gl_d16_lookup_timing_test.c` (one run per set so far) | us per not-found glGetUniformLocation/glGetAttribLocation, 14 name classes x 20000 calls | 10 runs x 3 sets | 10 x 3 x ~1 min = **0.7 h** |
| P4 | `gm_*` matrix timing: wall time per program from the gate's two passes (`run_matrix.sh`) | exists (hash only; timing is a new column, offline edit) | per-program wall time; flags programs > 1.5x gl2; NOT a 5 % claim (process start dominates, it is a tripwire for pathological slowdowns) | 3 passes x 3 sets | 3 x 3 x (one 432-program pass, unmeasured: est 40 min) = **6 h** |
| P5 | **UT2004** 4 map/preset configs (DM-Antalus high/low, ONS-Torlan high/low), seeded flyby 60 s | exists: `Tests/gamefps/ut2004_run_side.sh`, `Tools/game_fps_report.py` (earlier runs: 3-4 visits) | avg/min fps, p10 frame time, stall, screenshot | 10 visits x 3 sets, fresh boot before the block | 10 x 3 x ~6 min = **3 h** |
| P6 | **Doom 3** timedemo demo1, 1024x768 and 1920x1080, high/low | exists: `Tests/gamefps/doom3_run_side.sh`, `Tools/game_fps_report_d3.py` | fps, frame count identical across sets (state check), screenshot | 10 x 3 | 10 x 3 x ~6 min = **3 h** |
| P7 | **Halo** timedemo (only 800x600 high and 640x480 low possible) | exists: `Tests/gamefps/halo_run_side.sh` | fps, load stall | 10 x 3 | 10 x 3 x ~3 min = **1.5 h** |
| P8 | 2D compositing + WindowServer gestures (the userspace GA/VA path in WindowServer) | exists: `Tools/perf_2d_compare.sh`, `perf_2d_noise_compare.py` | gesture/composite times | 10 x 3 | 10 x 3 x ~4 min = **2 h** |
| P9 | Godot fps compare | exists: `Tools/godot_fps_compare.sh` (needs a Godot build) | fps | 10 x 3 | **2 h** (only if a runnable Godot editor/export is on the G5; otherwise dropped, say so) |
| P10 | Boss Rally | **not part of this definition**: Boss Rally runs on the G4 (RV250, Rage driver), which does not load the X1900 userspace under test; the G5 only builds it (user rule). A Boss Rally run would measure a different driver. Included only if the user says otherwise (Boss Rally perf is additionally on hold until source work is done: `feedback_bossrally_no_perf_until_source_done`). | - | - | 0 h |

Subtotal if all of P1-P9 are run at 10 visits: about **26 h** of G5 time (about 6 days at 4-5 h per overnight-free day; most blocks are scripted and unattended). A reduced "first verdict" set P1, P3, P5, P6, P7 is about **13 h**.
Offline work before the first G5 hour: P2 programs (~1 day), 3-set edits of `perf_gl_userspace_compare.sh` and the matrix timing column, `perf_three_way.py`, a dry run of every script with `sh -n` and a one-visit smoke run (included below as 0.5 h).
Block order (fewest fresh boots): fresh boot -> P5, P6, P7 with the three sets interleaved inside the same boot (userspace swaps only; the game process is restarted for every visit) -> P1, P2, P3, P8, P4 in the same boot -> rollback to gl2 + md5 -> done. A second fresh boot is only needed if a game wedges or the uptime gate (< 1 day) would be crossed.

### A.2 The D16 lookup-cost question
D16 (`FindClientUniformBindingLocationByName` / `FindAttribBindingLocationByName` not-found paths, #336/#338, fix b7f2a7aa) is a **backport cost fix**: gl2 is 2.3 to 27x stock on a not-found lookup (uniform 'nothere' 93 us), head 0.6 to 3.3x stock (worst 11.2 vs 3.4 us). Two separate questions:
1. **Micro:** P3 with >= 10 runs per set gives the measured ratio and its spread, 14 name classes, three sets. Criterion from the register: head not-found lookup "no more than a few x stock"; for the user's rule the number to read is the *share of a frame*, so:
2. **Real workload relevance:** one run per title (UT2004, Doom 3, Halo, 5 min each) with a dyld interposer counting `glGetUniformLocation`/`glGetAttribLocation` calls and how many return -1, and the time spent in them (rdtsc wrapper), at head. Share of frame time = calls/frame x worst per-call cost; pass if < 0.5 % of the frame in every title, so even the 3.3x worst case cannot reach the 5 % budget. Cost **1 h** (3 titles x 3 sets x ~5 min with fresh game restarts, plus the interposer build offline). If a title calls the lookups per draw call the P5-P7 fps numbers decide, not the micro ratio.

### A.3 Output
`Userspace/evidence_324/final_stage/perf/<block>/<set>/run<k>.txt`, `perf/SUMMARY.tsv` (workload, metric, stock/gl2/head median, IQR, ratios, A/A, verdict), md5 lines, loaded-image lines, uptime/CPU-idle lines; failures become `rebuilt-kext-defect` issues (never reopening an old one), regressions beyond 5 % with the profile of the slow function (existing `Tools/perf_bisect.sh` pattern) before any fix.

## B. REAL-WORKLOAD STABILITY of head

### B.1 What counts as pass (every item)
1. **No crash, no hang, no panic:** no new process crash log in `~/Library/Logs/CrashReporter`, `/Library/Logs/CrashReporter` and `/Library/Logs/CrashReporter/MobileDevice` beyond a list recorded before the block (listing + md5 before/after; the `Z` crashdump zombie and the known `fnfuzz`/test-tool crash logs are excluded by name), `panic.log` size and md5 unchanged, WindowServer pid unchanged for the block, `stability_watch.sh` shows no unreachable interval > 60 s except during an intended reboot (the Nov 7 ~7 min Ethernet drop is the known false hang: confirm before believing a hang).
2. **Same output hashes as gl2:** every self-checking test that has a hash (GL feature suite `gls_full` 83 outputs, `gm_*` matrix on stable programs, `compare_to_baseline.sh` normal and `--deep`, game screenshots, Doom 3 frame counts) equals the gl2 value; any difference is classified (deliberate D-entry / harness / defect) with the same evidence rule as the deviation tests, not waved through.
3. **kdpd armed** for every long phase (section 6) so a panic leaves a core/trace.
4. Loaded-image check (A rule 2) shows every GL process ran head.

### B.2 Items, duration, cost

| # | Item | Existing tool | Duration | Pass specifics | G5 cost (est) |
|---|---|---|---|---|---|
| S1 | **Soak** with the head userspace exported for the soak's processes AND WindowServer (the `soak_ku` wrapper): rounds of `perf_baseline`, `parity_test_harness` (87 calls), `--deep` (136 calls) | `Tests/soak.sh`, runbook phase 5 | 4 h, then once more **overnight 8-10 h** | `SOAK DONE rounds=N elapsed>=14400 transients_recovered=0`, 0 STEP-DIFF/TRANSIENT, redirect count == `ok rN perf_baseline` lines | **4 h + 9 h** |
| S2 | **Feature suite and compare_to_baseline** on head: GL feature suite (83 outputs), `compare_to_baseline.sh` normal + deep | `Tests/gamefps/gl_suite_installed.sh`, `compare_to_baseline.sh` | ~1 h | 0 DIFF / 0 EMPTY vs gl2 outputs; baseline IDENTICAL; panic.log unchanged | **1 h** |
| S3 | **Matrix v2 gate** on head vs gl2: two passes (forward/reverse), full 432 programs | `run_matrix.sh` | 2 x ~40 min (est) | head == gl2 on every stable program; the 2 known UNSTABLE programs (stale FBO attachment) listed unchanged, no NEW unstable program | **1.5 h** |
| S4 | **Games as stability, not speed:** UT2004 botmatch 30 min per map x 4, Doom 3 timedemo looped 20x, Halo timedemo looped 20x, on head, fresh boot per game block | `ut2004_run_side.sh`, `doom3_run_side.sh`, `halo_run_side.sh` (loop wrappers offline) | ~3 h | no crash/hang/panic, frame counts identical, screenshots equal gl2 at fixed frames | **3 h** |
| S5 | **Desktop session:** Quartz/Expose/Dock gestures, window moves, DVD Player on the generated disc (one side per boot, #190), `Tools/sweep_fresh_boots.sh` over the installed-application list, consumer scenarios `Tests/consumer_scenarios.md` | existing | ~3 h incl. reboots | no WindowServer restart, no app crash, DVD playback completes, sweep log all OK | **3 h** |
| S6 | **Reboot cycles with head installed system-wide** (boot-time install procedure `Tests/boot_time_install_procedure.md`): 5 cold reboots, each followed by login, `kextstat`, a 5 min GL smoke, md5 set check | procedure exists; the head image is not installed system-wide yet (it is swapped per run) | 5 x ~25 min | each boot reaches Finder+Dock, GLDriver from head loaded, no panic.log growth, checklist from section 1 for each reboot | **2.5 h** |
| S7 | **Long idle + periodic GL churn** (WindowServer, Dock, screen saver on/off, display sleep/wake x 10) | partly (`hwup_sampler`, `accel_idle_sample.c`) | included in S1 overnight | no change in WindowServer pid, GA/VA still loaded after wake | within S1 |
| S8 | **Rollback proof:** after S1-S7, `swap_us.sh gl2` and md5; machine returned to the pre-block state | script exists | 10 min | md5 line equals the gl2 list | 0.2 h |

Stability total: about **24 h** of G5 time, of which ~13 h is unattended overnight-style runs (S1). A reduced set S2, S3, S4 (UT2004 only), S1 4 h and S8 is about **10 h**.
Offline before the first hour: loop wrappers for S4, a head `soak` wrapper, the crash-dir listing script, a Z-aware precheck script, all dry-run with `sh -n` (about 0.5 day).

### B.3 Rules during B
- One long phase at a time; never alongside a soak, glstress, fast-clear modes, fuzzing or the matrix.
- Never kill by `pkill -f`; kill by PID found in a separate call. Never `killall` with sweeps running.
- Display re-handshake or an Ethernet drop during a phase is environmental only after confirmation (display mode log, `ping`), and the phase is repeated.
- A crash/hang/panic ends the phase, `panic.log` and the crash logs are pulled to `~/g5logs/<session>` before the reboot, the cause is investigated (static > simulated > live repro), and a new `rebuilt-kext-defect` issue is filed with a fix branch; the phase is re-run from the start after the fix.

## 5. Order and total cost

| Step | Content | G5 hours (est) |
|---|---|---|
| 0 | Offline preparation (scripts, P2 programs, loop wrappers, three-way report) and a one-visit smoke per script | 0.5 (+ ~2 days offline) |
| 1 | Precheck, fresh boot, A/A noise floor of P1/P3/P5 (gl2 vs gl2) | 1.5 |
| 2 | Performance block P1-P9, three sets interleaved | 26 (reduced: 13) |
| 3 | D16 real-workload counting | 1 |
| 4 | Stability S2, S3, S4, S5, S6 | 11.2 |
| 5 | Soak S1 (4 h daytime, 9 h overnight) | 13 |
| 6 | Rollback proof S8 | 0.2 |
| **Total** | | **~53 h full, ~28 h reduced** |

Constraint on timing: nothing can start until the G5 CPU is free (F's in-process glprog runs end ~tomorrow morning per the coordinator).

## 6. Things to settle with the user before running
1. Full (~53 h) or reduced (~28 h) plan; reduced drops P4/P8/P9, S5, S6 and the overnight soak.
2. Boss Rally: confirmed out (G4 driver is not the X1900 userspace).
3. Which image is "head" at the time (the plan assumes bb5744bd/39c99603; if GLEngine `gleng_final1` (convert-4args + #349 fix) is adopted it is a new image and the md5 lists change; ask H).
4. Whether `kdpd` should be armed from the existing `~/rung3/kdp_rehearsal` / `kdpwatch/status.sh` as is (status.sh is the pre-phase check; arming procedure to be read from the rehearsal before the first long phase, not assumed here).
5. System-wide install of head for S6 (a boot-time install changes the machine default; the rollback would be the boot-install backup procedure) versus per-run swaps only (S6 dropped).
