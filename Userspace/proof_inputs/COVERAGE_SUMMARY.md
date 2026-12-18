# READ FIRST (Dec 18, after H's real stock-side coverage run, pass 3, 138 rows measured)
**Real-run column, v5.1 snapshot (H, Dec 18, out13: 107 of 348 rows screened, chain20 still running cov8):** 94 hit and AGREE (real DT 0), 10 no-hit (incl. the 3 getTemporary rows from the older queue, now UNREACHED-NOT-RUN), 3 confirms in progress. DIFFs: 0 real DT in any confirm. Confirms: 49 VALID (100 real trials, stock-copy control 0, rotated control discriminates); 42 AGREE-undiscriminated (100 trials, 0 DT, rotated control did NOT discriminate: not closes). Per-row file: H's `v5_real_run_column.tsv` (not yet committed). Pending: remaining ~240 rows, 10 fill-dependent rows (run2 only, separate), 68 NULL-entry directed cases (not block coverage). The 138-row figure below is the older pass 3.
**Real stock-side coverage: 11 of 138 measured rows hit their target block (AGREE+HIT); 112 FAILED-SPEC; 14 no rot discrimination; 1 control fail.**
The 462 solver "REACHED" rows below are **emulator-reached, NOT real-run**: do not quote them as coverage.
Causes of the misses (all in the specs/harness, none in the images): (a) FNFUZZ_FAULT is ignored under FNFUZZ_GRAPHSPEC (fnfuzz bug, G asked to fix; 88 rows); (b) the real run executed the model's callees that the emulator had stubbed (fixed in the regenerated set: every path callee is stubbed with STUBFN, every indirect slot with `fnq`); (c) rows that need their STUBFN run (`...s`) were counted from the plain run.
Regenerated set: `solver_priority_dec18/` (priority 30 + all rows regenerated so far); the full 462-row regeneration follows.

# Solver-reached block coverage: real runs vs emulated only (perf-p2, Dec 18; real-run column to be filled when H's queue completes)
Corpus here = the three fnfuzz ledgers over libGLProgrammability (rz = plain, ctx, imp); 514 blocks have a solver row.
| ledger | blocks | REACHED, plain command | REACHED, needs STUBFN (internal callee) | REACHED, needs imp ledger row for FAULT | forced-entry only (emulated) | UNKNOWN / SOLVED-NOT-REPLAYED / NO-PATH (no ledger row recorded) |
|---|---|---|---|---|---|---|
| rz | 176 | 129 | 22 (+6 also imp row) | 19 | - | - |
| ctx | 253 | 135 | 67 (+9 also imp row) | 42 | - | - |
| imp | 32 | 30 | 2 | - | - | - |
| not in a ledger-keyed command (53) | 53 | 1 | - | - | 23 (SAME 16, inconclusive 4, not-run 3) | UNKNOWN 23, SOLVED-NOT-REPLAYED 6 |
Real runs completed so far (H, Dec 18): the first forced cases only (LogicOp, WritePrologNO: both sides fault in every forced state, signal differs); the 408/461 REACHED differential has not started (G5 not released). Emulated-only today: every block above.
STUBFN / indirect forcing (Dec 18, updated): 103 of the 106 internal-callee commands are now forceable and generated in `solver_specs_full/g5_cmds_stubfn.tsv`, run on `fnfuzz_stubfn2` (call-count STUBFN `SADDR=RADDR[:N]:VALUE`; head offsets from us_d230ada0). Direct internal callees use STUBFN (per-call schedules in path order); indirect calls (vtable/pointer slots) are forced by `fnq OFF IDX VALUE` lines in the regenerated specs (solver now keeps word loads aligned and records the cell each indirect call loads its target from). Not forceable yet (2): `_fde_split` 97c1dccc (loop) and `_CPPerror` 97b8741c (cell 0x400001a4 not placed in a node). `_fde_split` 97c1dc30 is forced with the new `arg N fnq` form (needs `fnfuzz_stubfn_cov2`, md5 d40accf7).
Specs for ~85 blocks were regenerated (specs, g5_cmds.tsv and results.tsv changed in `solver_specs_full`): H must re-stage them before running the STUBFN commands.
Reminder: `fnfuzz_F347` has no FNFUZZ_FAULT layer; the 88 FAULT commands and all imp-class commands need `fnfuzz_stubfn`/`stubfn2` (H pass 2).
