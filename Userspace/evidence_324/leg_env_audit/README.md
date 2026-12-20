# Leg-environment audit (Fork G, Dec 20): do head / same-copy / rot legs of a credited run use identical trial inputs?
Trigger: coordinator ingest gate (legs must record binary + SEEDOFF/RUNINIT/ARENA_KB/FLOATARGS/LISTCTX and be identical across legs).
## Facts
- G5 binaries named fnfuzz* (find depth<=3 under ~/rung3, `strings -a | grep FNFUZZ_SEEDOFF`): 180 binaries, 4 honour SEEDOFF: proof_h/cov/fnfuzz_cov3, fnfuzz_cov3n, fnf_F/fnfuzz_cov_pf, fnfuzz_cov_pf2 (binaries_seedoff_support.txt). fnfuzz_cov, fnfuzz_F344b, F347, Fsolo3, stubfn*, gcov, gs85 etc. do NOT. All other FNFUZZ_* knobs (RUNINIT, ARENA_KB, FLOATARGS, LISTCTX, PROFILE, NANCANON, STACKFILL*) are read by both fnfuzz_cov and fnfuzz_F344b (getenv sets identical apart from COVBLOCKS/COVOUT).
- So SEEDOFF is a no-op in j135/j123 and every fnfuzz_cov/F344b/Fsolo3 run: all legs plain seeds, legs identical. Mismatch can only arise when one leg is a SEEDOFF-honouring binary and another is not.
## Scan
- 70 H j-scripts + 220 proof_ledger scripts (local) + G5-side ~/rung3/*.sh, fnf_F/*.sh, proof_h/*.sh, proof_h/*/*.sh, gld6/jobs/*.sh: ZERO scripts invoke both a honouring and a non-honouring binary. 48 scripts set SEEDOFF; those using cov_pf/cov_pf2/cov3 (gp/, g3/, pg/, gpd/, audit/) run all their legs in the same honouring binary (e.g. run_gqs.sh: head+same+rot all fnfuzz_cov_pf, SEEDOFF=9000).
- Inline per-invocation env differences inside one script (34 scripts with >=2 invocations): only post_c2.sh differs materially (rot17c via F344b vs gs85 imp3 same/rot with COMMON env: different runs, not legs of one row); the rest differ only in TRIALLOG/DUMP*/LISTDIFFS (cosmetic).
## Count of credits affected by a leg-env mismatch found by this audit: 0
## Not covered (cannot be decided from scripts)
- A credit whose legs were run by different scripts/times (e.g. head in one job, same/rot in a later job) and for which the later script is not in proof_ledger or the G5 dirs above.
- Runs launched interactively (no script). Runs whose script uses a variable binary ($B) resolved at call time.
- Per-run recording: head.out/same.out do not record binary+env; recommend ingest to require a `legs.env` file (binary md5 + sorted FNFUZZ_* env) per leg and compare.
