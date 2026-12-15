## Audit of the 1,340 GLEngine plain27 rows (VERIFIED-DIFFERENTIAL at 12 trials, now COVERED-LOW-TRIALS)
| item | value |
|---|---|
| trials per row (head vs stock) | 12 for all 1,340 (upper bound of informative trials; per-trial informative counts not recorded) |
| rows with fewer than 50 non-uninformative trials | 1,340 of 1,340 (hence COVERED-LOW-TRIALS; rerun at 60 trials queued, 2 shards) |
| rows sharing the seed set with their controls | 1,340 of 1,340 (seed = f(trial, row id) only; head, stock-copy and rotated runs see identical inputs) |
| second-seed sample | 20 random rows (python random.seed(20261215)), fnfuzz_cov3 FNFUZZ_SEEDOFF=1000, 24 new trials/row, head + stock-copy control + rotated control + coverage |
| result | **19 of 20 held** (0 DIFF, 0 SAMEDIFF, rotated control differs, 100% blocks hit again); 1 row did not hold: `_glPixelZoom_ListExec` - head 0 DIFF and full coverage, but its rotated-control partner in the 20-row sub-ledger behaved identically (no differing trial), so no control pair on this seed set. Not a head difference; the row stays COVERED-LOW-TRIALS and is decided by the 60-trial rerun with its own controls |
Files: Userspace/proof_inputs/audit/ (names, sub-ledgers, block map, outputs, audit.sh).
