# Draw100Tri+Flush is bistable on the STOCK driver (Dec 3 2026, G5 Quad, stock kext 4.1.9, no rebuilt code, no environment)
Data: `~/g5logs/final_eval/dec02/slowstate/` (perf_bisect_summary.log = every trial below; perf_state_exp*/ ; series), G5 `~/rung3/perf_bisect/`, `~/rung3/live310/`. Tools: `Tests/perf_bisect.sh`, `Tests/perf_series.c` (perf_baseline + one `SERIES i t draw_ms` line per iteration), `Tests/perf_draw_loop.c`.

## Observation
`glcycle.Draw100Tri+Flush` (perf_baseline: 100 x glBegin/3 vertices/glEnd + glFlush on a fresh pbuffer context) has two states, about 0.118 ms and about 0.215 ms (+80 %); no other perf_baseline metric moves (Teardown +14 %, ReadPixels +4 %). The state is **sticky across processes** (15+ min idle without recovery, a reboot always starts fast) and **flips inside one process** (per-iteration series):
* first run after a boot: iteration 0 = 0.32, iterations 1-8 = 0.22 (whole iteration 12 ms), iteration 9 on = 0.117 (iteration 6.6 ms) to the end;
* after a 20000-round single-context draw loop: iterations 1-4 = 0.115, iteration 5 on = 0.21 for the rest of the run and for every later process (400 iterations, 3.3 s, 0.219 median).
`sample` of a one-context draw loop: 86 % of wall time is in `mach_msg_trap` below the driver's flush path in BOTH states (the flush kernel round trip), so the difference is in the kernel/GPU side of the flush or its latency, not in vertex submission.

## Not the cause (each tested)
* Time since boot / idle time (11 min idle: still fast). CPU frequency (2.5 GHz constant in every run). Display state (identical env.txt in fast and slow runs: 1920x1080@60, mirror off, idkind id0=0x4 id1=0x0).
* Godot (never ran in the experiment; both Godot steps died at once: bootstrap_register 1100). Killing a running GL client with `kill -9`. The GL windows group alone (11 variants, every one alone, groups, attached-ssh and Terminal launches: always fast).
* Busy CPUs: 0, 1, 2, 3, 4 `while :; do :; done` hogs while running perf_series 100 x4 each: 0.220-0.226 in every case (state unchanged, so not simple CPU placement of the client).
## What triggers a flip (sequences that produced the slow state, fresh boots)
`multitex` (Tests/userspace/gl_feature_glsl_multitex_discard_test.c, offscreen pbuffer program) then `win:0,30,1,24,resolve` (T18, T13...): slow. All 16 features then all 11 windows (T9): slow. Features alone, windows alone, features after windows, `multitex` + one basic window: fast. A 20000-round draw loop also left the next process slow (h2). So several activities can flip it; no single deterministic trigger is established.
## Consequences
* Not a regression of the rebuilt code: stock userspace/kext shows the same states (219 us stock vs 225 us rebuilt in one slow state; 123 vs 123 in a fast one). The earlier "hot-swap artifact" explanation for 0.202 ms was probably this state too.
* Perf comparisons of Draw100Tri+Flush are only valid between runs in the SAME state: record the state (per-iteration series or min/median of a 100-iteration run: ~0.12 fast, ~0.21 slow) and re-run after a reboot when the states differ.
* Mechanism NOT established (kernel/GPU-side flush latency state; candidates not tested: GPU clock/power state, ring/command buffer memory placement, workloop wake-up path).
