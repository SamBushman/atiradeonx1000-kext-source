# fnfuzz_cov - basic-block coverage of the stock side of an fnfuzz run (fork H, proof ledger)

Copy of fnfuzz_F344b.c (F344b is untouched) + `cov_load / cov_install / cov_on_trap` (marked in the source). Build on the G5 (needs safe_fork.h, triallog_sync.h from fnf_F):
  gcc -std=gnu99 -O1 -o fnfuzz_cov fnfuzz_cov.c -lm
Run: FNFUZZ_COVBLOCKS=blocks.tsv FNFUZZ_COVOUT=hits.txt <usual fnfuzz env> ./fnfuzz_cov LEDGER STOCK IMAGE TRIALS [rows]
  blocks.tsv: `python3 Tools/userspace/proof_cov.py blocks --ledger LEDGER --stock STOCK_MACHO --out blocks.tsv` (reachable block leaders from the stock bytes; INDIRECT flag for bctr/bcctr)
  merge:      `python3 Tools/userspace/proof_cov.py merge --meta blocks_meta.tsv --blocks blocks.tsv --hits hits.txt --out coverage.tsv`
Mechanism: in the forked child, stock side only, each leader word becomes a trap (0x7fe00008); the SIGTRAP handler logs `id seed mode addr`, restores the word, flushes, returns. Traps that are not ours are chained to the handler installed before (the harness guard sites on indirect calls).
Control (covtest.c + covtest_led.tsv): a never-taken block (`cov_b` +0x44, s == 12345) is reported uncovered, all others hit.
proof_run.sh = head-image run + stock-copy control + rotated control for one ledger (GA/VA/libGL); run_glcov.sh = the GLEngine plain27 coverage run.

## FNFUZZ_PATCHFILE (fork G, Dec 15, branch `fnfuzz-patchfile`; also in `Tests/userspace/fnfuzz.c`)
Directed state for a trial, so a coverage-gap row can be driven into a block that a random arena never reaches. `FNFUZZ_PATCHFILE=<tsv>`, one patch per line, tab-separated, `#` and blank lines ignored:

    function<TAB>trial_or_*<TAB>arena_addr<TAB>value<TAB>width

- `function` = the ledger name; `trial` = the trial index exactly as printed in the DIFF/DT lines (0-based, independent of FNFUZZ_SEEDOFF) or `*` for every trial; `arena_addr` = absolute (`0x50002868`) or an offset below 0x80000 (`0x2868`); `value` hex, stored big-endian; `width` 1, 2 or 4 (default 4).
- Applied in the forked child, after the random fill / FNFUZZ_LISTCTX / FNFUZZ_PATCHES / FNFUZZ_APATCHES and before the stack fill and the call, **identically for the stock and the rebuilt image** (and for the stock-copy and rotated controls). The coverage binary counts the block hits of the directed trial as usual.
- Recorded: every applied patch is a `PATCH fn trial N img S|R addr A value V width W` line in the FNFUZZ_TRIALLOG file (before the `RUN` line of that trial); with FNFUZZ_VERBOSE it is also printed to stderr (`patchfile: ...`).
- An address outside the arena or a width other than 1/2/4 stops the child with exit 9 and a message `fnfuzz: FNFUZZ_PATCHFILE: bad patch for ...` (shown as an "uninformative" row).
- Build as before (`gcc -std=gnu99 -O1 -o fnfuzz_cov fnfuzz_cov.c -lm` in fnf_F). Test: `patchfile_test/pf_test.sh` + outputs.

Example (ffvpSetOutputRoute, dir300 ledger, FNFUZZ_LISTCTX=1 so ctx = arena+0x1000; block 0x4fc98 needs `*(char*)(ctx+0x1868) != 0`):

    ffvpSetOutputRoute<TAB>*<TAB>0x50002868<TAB>1<TAB>1

Test result on the G5 (50 trials, GLDriver head f7ee837f image vs stock copy, same env as dir300_B): without the patch block 0x4fc98 is hit 0 times; with it 50 of 50 trials (stock-side coverage hits `111 <seed> 0 4fc98`), differential 0 DIFF (PASS). The control (stock vs a byte copy of stock) for this function differs on 50 of 50 trials with or without the patch: the known slot effect of wild stores into the neighbouring image's text (use FNFUZZ_MAPZERO with the stored-to page for a clean control). Several lines for one function drive a 2-block row (e.g. two bytes); a line per trial index drives different states in different trials.
Block 0x1959cc of R300MachineAssembler__rgbSelectForAlphaSource needs SelectWord__areCompatible(swizzle & 0xffffff00 | 4, swizzleWWWW_001b2ac4) != 0: that is not an arena byte but the result of a comparison of the 4th-argument-derived word with a constant in the image, so it is driven by the argument (FNFUZZ_APATCHES sets an argument; the swizzle word is arg 6 = `ia[5]`: pick a value whose masked word equals the constant's) rather than by FNFUZZ_PATCHFILE.
