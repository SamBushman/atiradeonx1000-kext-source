# Solver-reached block coverage: real runs vs emulated only (perf-p2, Dec 18; real-run column to be filled when H's queue completes)
Corpus here = the three fnfuzz ledgers over libGLProgrammability (rz = plain, ctx, imp); 514 blocks have a solver row.
| ledger | blocks | REACHED, plain command | REACHED, needs STUBFN (internal callee) | REACHED, needs imp ledger row for FAULT | forced-entry only (emulated) | UNKNOWN / SOLVED-NOT-REPLAYED / NO-PATH (no ledger row recorded) |
|---|---|---|---|---|---|---|
| rz | 176 | 129 | 22 (+6 also imp row) | 19 | - | - |
| ctx | 253 | 135 | 67 (+9 also imp row) | 42 | - | - |
| imp | 32 | 30 | 2 | - | - | - |
| not in a ledger-keyed command (53) | 53 | 1 | - | - | 23 (SAME 16, inconclusive 4, not-run 3) | UNKNOWN 23, SOLVED-NOT-REPLAYED 6 |
Real runs completed so far (H, Dec 18): the first forced cases only (LogicOp, WritePrologNO: both sides fault in every forced state, signal differs); the 408/461 REACHED differential has not started (G5 not released). Emulated-only today: every block above.
STUBFN: 34 of the 106 internal-callee commands are generated (`solver_specs_full/g5_cmds_stubfn.tsv`); 72 are not forceable with `name:value` (60 call through a function pointer/vtable, 12 need a different return per call: need the optional `name:N:value` call-count variant).
