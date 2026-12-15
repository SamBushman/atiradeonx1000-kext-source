# Solo-mode full-ledger verdicts (GLDriver/glprog head vs stock), Dec 15 2026
Method: `FNFUZZ_SOLO` (branch fnfuzz-solo-mode, binary fnfuzz_Fsolo3, `solofull.sh`): 4 single-image runs per ledger with identical-length argv/env/image paths: Sstok, Rreal (rebuilt head), Rcopy (stock byte copy, ledger reb_off = stock_addr), Rrot_ (copy, offsets rotated by one row). Per-row verdicts by `Tests/userspace/solo_verdicts.py`.
Columns: id, name, verdict, trials (compared), n14_excluded (trials with status 14 on any side: never a result), control_differ (Sstok vs Rcopy, must be 0), mismatch_differ (Sstok vs Rrot_, must be >0), real_differ (Sstok vs Rreal).
Verdicts: AGREE = clean control, working mismatch, 0 real differences (on these random trials only; not a proof); DIFF = clean control, working mismatch, real differences (cause NOT established unless noted elsewhere); UNCOVERED-* = row cannot be judged (reason in name).
r3 ignored on void ('v') rows. Raw AT/DT lines in raw/*.at.gz.
