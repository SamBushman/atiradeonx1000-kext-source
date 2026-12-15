# fnfuzz_cov - basic-block coverage of the stock side of an fnfuzz run (fork H, proof ledger)

Copy of fnfuzz_F344b.c (F344b is untouched) + `cov_load / cov_install / cov_on_trap` (marked in the source). Build on the G5 (needs safe_fork.h, triallog_sync.h from fnf_F):
  gcc -std=gnu99 -O1 -o fnfuzz_cov fnfuzz_cov.c -lm
Run: FNFUZZ_COVBLOCKS=blocks.tsv FNFUZZ_COVOUT=hits.txt <usual fnfuzz env> ./fnfuzz_cov LEDGER STOCK IMAGE TRIALS [rows]
  blocks.tsv: `python3 Tools/userspace/proof_cov.py blocks --ledger LEDGER --stock STOCK_MACHO --out blocks.tsv` (reachable block leaders from the stock bytes; INDIRECT flag for bctr/bcctr)
  merge:      `python3 Tools/userspace/proof_cov.py merge --meta blocks_meta.tsv --blocks blocks.tsv --hits hits.txt --out coverage.tsv`
Mechanism: in the forked child, stock side only, each leader word becomes a trap (0x7fe00008); the SIGTRAP handler logs `id seed mode addr`, restores the word, flushes, returns. Traps that are not ours are chained to the handler installed before (the harness guard sites on indirect calls).
Control (covtest.c + covtest_led.tsv): a never-taken block (`cov_b` +0x44, s == 12345) is reported uncovered, all others hit.
proof_run.sh = head-image run + stock-copy control + rotated control for one ledger (GA/VA/libGL); run_glcov.sh = the GLEngine plain27 coverage run.
