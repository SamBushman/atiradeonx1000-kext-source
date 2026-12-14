# Fork F restart plan after the G5 hard reset (written locally, no G5 access; all ssh probes stopped)

Valid-run rule: a run counts only if it started with `ulimit -u 280`, used fnfuzz_F344 (or a harness with the fork check), AND ended rc=0 with no FATAL line. Everything since 08:18 G5 clock is invalid unless its output ends with rc=0, no FATAL. Partial outputs are logs only.

## FIRST CALL after the go-ahead (one read-only ssh): `sh ~/rung3/fnf_F/info2.sh`
(the script is local at ~/rung3_f_tmp/info2.sh, copy it first; it already prints) the _gldModifyTextureLevel ledger check:
- `.n` row: `12 _gldModifyTextureLevel 8e80 8e50 204 ipnn v`, anchor `_gldAllocVertexBuffer 1b1e0 1e160`
- compare with the `.h` row and `.c` row of ~/rung3/g181/gldF/gldptr_rz.*.tsv, and with `nm` of gld_f7ee837f (head) and gld_r3parity.
- if the head nm address of _gldModifyTextureLevel != 8e50 (col 4) -> `.n` is the wrong ledger for head: the d_rr/gld_MTL rerun (st=10 vs 0 in many trials) is meaningless; say so in the evidence, use the `.h` ledger only (rerun gld_MTL alone with `.h`).
- if it matches -> a real stock-vs-rebuilt difference: file its own issue (rebuilt-kext-defect or stock-driver-bug per evidence) with gdb-696 on trial 0 (FNFUZZ_ONE=R:0 / S:0, the g1.cmd/g_psn.cmd technique in d_gsub).
- also prints: user count/load, ps snapshot, launcher provenance, log340b (#340 result), crash-log tail.

## Runs to repeat from scratch (all lost or invalid)
glprog b7 (image us_b7f2a7aa, row 221 excluded and recorded UNCOVERED, #343), F344 + TRIALLOG + inflight:
1. ctx NaN (100 trials) - the 16-chunk run from 09:08 never produced a RESULT.
2. ctx plain chunk 7 (rows @420,59, 300 trials) - killed at 09:07; chunks 0-6 and c3b results are earlier (before the window, valid, from the old harness with no fork failure evidence: c0-c6 finished by 04:44; they predate the 05:26 halt and the cap window).
3. imp plain (300) and imp NaN (100) - killed/invalid. Ledger full_glprogb7_imp_no221.tsv.
4. rz plain (300) and rz NaN (100). Ledger full_glprogb7_rz_no221.tsv.
GLDriver head (gld_f7ee837f), head ledgers (.h): gldptr_rz.h plain 150 / NaN 50, gldptr_ctx.h plain 150, gldptr_imp.h plain 150 (INTERPOSE + nargs_gld.tsv). The gldptr_rz.n runs (plain from 07:52, NaN from 09:59) are invalid in any case.
Already valid and kept: the 3 reruns of the st=99 rows (InitializeGlobalPools, _PPParserScopeAddIdentifier, __ZeqRK12ParseOperandS1_: rc 0, 0 differ; started 09:08 with ulimit 280 + F344; they ran while the user count was >= 100 but their output has no FATAL) - to be re-confirmed in the next run if the coordinator wants stricter.
Invalid/lost: d_rr runs started at 08:58 without ulimit (moved to d_invalid_lockout); gld_MTL (.n question); #340 two-row rerun (log340b never read; the run used no ulimit raise and old harnesses; rerun after the address check, rows 0+1, with ledger rows from the head image, also on p315b as control).

## Other pending
- fsync benchmark: ONE call, TRIALLOG fsync every trial vs every 20 vs none, 6 rows x 100 trials, report trials/s and load. fnfuzz needs an env knob for "fsync every N": not implemented (FNFUZZ_TRIALLOG fsyncs every fork). Patch trial_log: `FNFUZZ_TRIALLOG_EVERY=N` (fsync only when nrun % N == 0), build fnfuzz_F344b after the go-ahead (builder, one at a time). Without that knob, only every-trial vs none can be measured.
- #340: single-row ledger gave live 0/200 on both images and both harnesses (so the setup, not the harness fix, was wrong: the Dec 7 sweep ledger had _gliGetVersion as row 0); two-row rerun result not read.
- Stale-ledger retype reruns (Tests/userspace/fnfuzz/{glprog,gld}.tsv, 293decc3): not started.
- Evidence notes to write: #344 comment already posted (7708802573); RESULTS.md update with the lockout-window classification; memory file update (project_fork_f_glprog_gldptr_dec14.md) and MEMORY.md index line (still missing).

## Launch rules
ONE sequential launcher (seq_il.sh, local copy at ~/rung3_f_tmp/seq_il.sh): at most 3 fnfuzz parents, my share <= 40, user total <= 80, `ulimit -u 280` first line of every script, F344 binary, TRIALLOG on (fnfuzz_par_il.sh), inflight.txt line per run, no `sync`, no probe loops.
