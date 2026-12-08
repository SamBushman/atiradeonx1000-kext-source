# #213 re-measurement on the current image set (Dec 7 2026, G5 stock kext, no code change)

Image: GLDriver gld_3d856334 (static code model) + GLEngine gleng_p315b, via `~/rung3/ut_env_2593a8cd` (redirect proven: `gld_2593a8cd` line in the rebuilt outputs). Method as #213: `Tools/gamefps/microbench/pcd.c` (rebuilt on the G5 from the repo), `PCD_REPS=7 PCD_MUL=100`, 5 interleaved rounds stock/rebuilt with the order alternating each round (`pcd_ab.sh`, log `ab.log`, outputs `stock_N.txt`/`rebuilt_N.txt`). Per-round spread < 1 % on every row.

| path | stock us/draw | rebuilt | delta | Nov 4 `mix` image (#213) |
|---|---:|---:|---:|---:|
| arrays 3tri | 0.346 | 0.299 | -13.6 % | - |
| arrays 100tri | 6.014 | 6.017 | 0.0 % | parity |
| elements 300 / 900 idx | 6.015 / 18.042 | 6.015 / 18.045 | 0.0 % | parity |
| elements col+tex 300 | 7.739 | 7.719 | -0.3 % | - |
| tex rebind each draw | 2.820 | 2.607 | -7.6 % | +1.2 % |
| blend toggle + draw | 2.166 | 2.083 | -3.8 % | - |
| arb prog env param change | 1.976 | 1.890 | -4.4 % | +7.4 % |
| **matrix change + draw** | 1.756 | 1.826 | **+4.0 %** | +5.6 % |
| **lighting move light** | 2.641 | 2.828 | **+7.1 %** | +5.5 % |
| immediate quad | 0.302 | 0.313 | +3.6 % | parity |

#213's criterion (every state-change path within 3 %) is met for arb env and tex rebind (now faster), NOT met for matrix change (+4.0 %), lighting (+7.1 %) and, newly, immediate quad (+3.6 %, 0.011 us). Absolute gaps 0.07 to 0.19 us per draw. Real workloads: games within 2.3 % (Phase 9), glperf REGRESSION 0 (gld_program_switch_315.md).

## Where the extra time is (Shark, `pcdshark2.sh` via Terminal/Aqua session, 8 s time profile per run, `shark/`)

`shark/shark_cmp_output.txt` (us/draw = Shark % of the run's own pcd median):
* lighting move light: stock 2.710 / rebuilt 2.921 in the Shark run. GLDriver 1.724 -> 1.878 (+0.155); GLEngine 0.539 -> 0.520 (-0.019); libGL, libSystem, kernel, pcd unchanged (|delta| <= 0.004); unreadable pseudo-addresses (userspace trampolines) +0.074 (not attributed).
* matrix change + draw: stock 1.806 / rebuilt 1.967. GLDriver 0.695 -> 0.873 (+0.178); GLEngine 0.544 -> 0.494 (-0.050); the rest unchanged.
So the whole gap is inside the GLDriver; nothing in GLEngine, libGL, the kext or the harness.
Per-function split is NOT available for the stock side: its GLDriver is stripped, Shark lumps non-exported functions under the nearest exported symbol (`gldInitDispatch` 0x88c0 bytes, `gldGetQueryInfo` 0x62f0, ...). Where the stock lump starts on a function, the ledger mapping (`funcmap_gld.tsv`, load offset 0x1146000 checked on `gldUpdateDispatch` / `gldInitDispatch` / `gldGetQueryInfo`) gives names; stock `programFillStateConstants` ~13.1 % (0.355 us) vs rebuilt 13.2 % of a longer run (0.385 us) and `gld_validateDirtyState` 8.4 % (0.228 us) vs 9.1 % (0.266 us) are the two comparable hot functions in the lighting test. Rebuilt code is larger there (`programFillStateConstants` 0x1550 vs stock 0x115c bytes, `gld_validateDirtyState` 0x215c vs 0x1de8). The per-function comparison for the remaining ~1 us of GLDriver time was not established.

Not done (needs a decision): any code change. #213's own history (and the microbench README) says results move +-4-5 % between builds that differ only in unrelated code layout on the 970, so tuning to within 3 % is a layout lottery unless a specific instruction-level cause is found (candidates in #213: rlwinm+or instead of rlwimi, remaining double FP, `gld_validateDirtyState` / `programFillStateConstants` size).
