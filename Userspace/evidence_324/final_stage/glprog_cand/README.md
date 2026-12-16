# glprog in-process DIFF rows (F table d2dc273e): triage by fork G, Dec 16

Input: F's `Userspace/evidence_solo_dec15/inproc/glprogb7_{rz,ctx,imp}.tsv` at d2dc273e (stock md5 7f9f4e4e vs head us_b7f2a7aa libGLProgrammability b3f46dfb, fnfuzz_F343 in-process, rz 13 / ctx 16 / imp 15 DIFF rows = 44; the 45th row of dcc5256f, imp 433 `std::string::compare(mm)`, is AGREE in d2dc273e). Rows and verdicts: `gldptr_triage.tsv` (prefix `glprog_rz:`, `glprog_ctx:`, `glprog_imp:`).

Method (all G5 jobs <= 2 at a time, kill by PID, outputs under ~/rung3/gp_g):
1. `scripts/extract.py` + the raw real runs: every AT/DT line of the 44 rows whose (status, digest) differ, or whose r3 differs for a non-void row (the verdict script's rule) -> `data/real_differing_trials.tsv` (594 distinct trials; the table's real_differ counts only trials present in all three runs).
2. `scripts/one.sh` (row-at-a-time rerun with F's env; FILL1/FILL2 override) + `scripts/census.sh`: one gdb ONE-mode run per (row, image S|R, trial), sampled to 8 trials per row/image: fault kind, EA, pc, function, instruction -> `data/census.tsv`. `scripts/census2.sh`: arena words at the pointer arguments -> `data/census2.tsv`. `census3.sh`: word at this+0x2c for Binding::GetString (`data/census3.tsv`). `census4.sh`: byte index of _PPCRuntimeCompilerGetOffsetInRegister for all 150 trials (`data/census4.tsv`).
3. `scripts/mz.sh`: FNFUZZ_ONERUN + FNFUZZ_MAPZERO equalisation (`data/mz_81.out`).
4. `scripts/rep1.sh`: FNFUZZ_REPAIR rerun of each both-fault differing trial (fnfuzz_cov_pf, SEEDOFF=trial; the patched arena goes to both images) -> `data/rep1A.tsv`, `data/rep1B.tsv`.
5. `data/arena_diffs.txt`: post-call arena diffs of the four digest-differing trials.
6. `scripts/build_triage.py` generates the rows from these data.

Result (44 rows): harness effect 29 (proven: 81 mapzero; 156/135 domain split; 431, 434, 435, 432 base decomposition; the rest reasoned, not proven), deliberate 10 (542, 543 = D28 consequence, proven by domain; 220, 181, 223, 184 = D15/D16 not-found column loop; 243, 245, 212, 214 = D15 lookup change; function-level), verdict-script artefact 3 (73, 71, 254: r3 of a double-returning function), stock-driver-bug 1 (295 = #321, domain shown), imp 118 closed Dec 16 (static trace: the tail is a dead duplicate fragment reading uninitialised callee-saved registers/locals; head allocates one register for picBase and parseContext, stock two). Rebuilt-kext defects found: 0, no new issue.
Nothing here is an AGREE: every row stays NOT-ESTABLISHED/not AGREE; "closed" means the differing trials are explained, not that the functions are equivalent past the first fault.
