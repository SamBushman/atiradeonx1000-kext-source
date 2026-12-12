# #324 write-up DRAFT (laptop-side, 12:55; G5 halted ~12:46 - every G5 number below is only what was complete BEFORE the halt; anything marked PENDING has not been run)
Status: #324 stays OPEN. Nothing here has been installed or pushed as a fixed corpus.

## Criteria (literal, from the issue)
1. every function in the `r3_live_ret_candidates` set is classified fixed (returns stock's r3 on every path) or void-by-evidence;
2. `fix_identity_ret.py` applied to GLEngine, GLDriver, GA, VA, libGL with fnfuzz/ctxfuzz unchanged (0 new differences), difftest pass count reported;
3. "A COVERAGE=1 image of each corpus runs its differential suite with the same outputs as the non-instrumented image."

## Criterion 1 (glprog; tools: fix_r3_returns.py 435e04b3 pushed)
* Fixer list for the v15 tree (fix_all16_glprog.txt): 308 FIX (ENTRY 98+2 void, CALL 3, TRACK 205), 141 SKIP = OTHER exits 100, track 31 (call-looking token / wide or narrow lhs), frame object 7, unparsed header 2, ENTRY/CALL leftovers 1. Per-row disposition for all rows: per_row_v11.tsv, classification_all439.tsv. Rows still SKIP are NOT met (e.g. `_GetRegisterTypeInfo`: OTHER exits - stock returns a computed value on some exit; needs per-exit modelling). They are listed as blockers, not closed.
* Regression found by forced-r3 fnfuzz and fixed in the TOOL (not guarded): `__ZNSbIc..C4IPKc..` returned `this` in v15 (rr_ stale because the wrapped call `data = NAME\n(args)` was not joined by join_stmts); stock returns the `_S_construct` result. Same untracked pattern fixed in `TSymbolTableLevel::relateToOperator`, `TPPStreamCompiler::removeOrphanedCompilerTemp` (v17 = v15 + those three function rewrites, commit 28da98c9). A scan of the other corpora found no instance of the pattern.
* v17 image diff (static, done): vs v15 exactly 3 functions differ (removeOrphanedCompilerTemp FRAME, string constructor MOVES = now identical to baseline code, _glpWriteSourceOperandType operand-only); vs baseline 116 differing (MOVES 67, REGALLOC 28, SEMANTIC 6, FRAME 15). The -0x10 pic/branch operand shift is the text start moving +0x10 (text 16 bytes smaller, end fixed): 1897 text symbols +0x10, 0 data symbols moved, 1260 functions operand-values-only, 668 identical, 2 real. See v17_image_diff.md.
* forced-r3 fnfuzz on v15 (plain/rz/ctx completed; imp INVALID: default nargs 8, file renamed imp.out.defaultnargs_invalid): plain 6 differ, rz 11, ctx 15. In every examined row the machine code is identical to the baseline except the regression above, i.e. the diffs are pre-existing (baseline differs too: six plain rows 300 trials: 36/299/107/300/122/22 differing; stock-vs-own-copy 0/1800) but they are NOT yet classified (what differs, which word, defect vs artefact). PENDING: ___frame_state_for (rebuilt SIGALRM 12/12: hang in an unwinder callee, find pc with FNFUZZ_ONE+gdb), __ZNSsC4EPKcRKSaIcE, the other plain/rz/ctx rows. A rebuilt defect that is not #324 gets its own issue with the four sections.
* forced-r3 on v17 plain/rz/ctx/imp: PENDING (G5 halted). The string-constructor row matching stock's r3 is the proof wanted.
* Import nargs: all interposed runs after 12:22 use FNFUZZ_IMPORT_NARGS=nargs_run/nargs_glprog.tsv = canonical Tests/userspace/nargs/glprog.tsv (check_nargs.py: 0 differing rows); startup line "argument counts for 2 of 2 imports", no WARNING; fnfuzz rebuilt from committed source (b1101e9b). Baseline imp (valid): 337 functions, 9 differ. v17 imp: not completed.

## Criterion 2
GLDriver fix_identity_ret 50 functions, VA 4, GA/libGL/GLEngine 0 (as reported earlier). fnfuzz/ctxfuzz "0 new differences" and difftest pass count on the changed corpora: PENDING.

## Criterion 3 (COVERAGE=1 image, same outputs as non-instrumented)
| corpus | COVERAGE=1 image | result |
|---|---|---|
| glprog v15 (us_aa28d05f) | yes | suites newsh 79/79, 141 141/141, 403 403/403 identical; glprog_test, interp PASS; prog levels 3-0 and covlv as reported; direct test PASS-with-expected-diffs (11 expected, 0 unexpected; byte-identical output to non-instrumented) |
| glprog v17 (us_fe8d9d22) | yes, built | suites (non-instrumented v17 vs baseline/v15) done: identical per-shader outputs, 403: 216/187 as baseline, glprog_test + interp_emulator + interp_noise PASS; head_cov: newsh 79/79, 141 141/141, 403 403/403 identical. covlv, prog L3-0, direct, r3 plain/rz/ctx: PENDING (halt) |
| GLEngine | no COVERAGE image built for v16 | not run |
| GLDriver | not built | not run |
| GA | not built | not run |
| VA | not built | not run |
| libGL | not built | not run |
Criterion 3 is therefore met for glprog (v15 complete, v17 partial) and NOT met for the other five corpora.

## Direct test
Literal criterion 3 includes the differential suite; the direct test now has an explicit expected-differences list (11 lines, #23+#26 / #15+#24 backport behaviour, control image ctl_c4 proof) and FAILS on any other line (negative test shown). See direct_test_explained.md.

## Open / not met
Criterion 1: all SKIP rows; Criterion 2 tests; Criterion 3 for 5 corpora; unclassified fnfuzz rows (plain 6, rz 11, ctx 15, imp 9 baseline); v17 test chain beyond the suites.
