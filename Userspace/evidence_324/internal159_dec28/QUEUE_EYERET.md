# Eye-interpolator return-register confirmation (G, Dec 28 ~11:35 G5) — FIRST in queue per coordinator
Question: do the rebuilt _gleInterpolEye* functions leave a different r3 (need i) / f1 (need d) than stock? Emulator says yes in 17 rows; stock values are scratch leftovers, no direct caller reads them (see README_EYERET.md).
Jobs (100 trials, FNFUZZ_FLOATARGS=1, ARENA_KB=256, head + same-copy + rot as usual, blocks = blocks_cf_all.tsv true-extent, ledgers typed per ret_need):
 1. spec auto_cf_00.spec (md5 see md5 list in README) ledger ledger_eyeret_00.tsv  (12 rows: 9 expected DT, 3 controls NO0000/NO0010/NO0100 expected 0)
 2. spec auto_cf_01.spec ledger ledger_eyeret_01.tsv (9 rows: 8 expected DT, AllFlat control expected 0)
Expected native evidence: head-leg DT lines with st=0 and r3 (or f1 via digest) differing, same-copy 0.
