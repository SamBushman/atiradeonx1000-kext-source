# VERIFIED-DIFFERENTIAL (proposed X = 100% of stock-reachable blocks, each uncovered block listed)

A function is VERIFIED-DIFFERENTIAL when ALL hold for a run of the HEAD image:
1. clean stock-copy control for this row (0 differ) AND mismatch/rotated control for this row differs (or the row is marked uninformative-by-design with a stated reason);
2. zero unexplained DIFF for this row (every DIFF is classified: deliberate deviation with test, or fixed and rerun);
3. block coverage: 100% of the stock function's basic blocks that are reachable (static CFG) are executed by at least one non-uninformative trial of the run; every block not executed is listed in coverage_unreached with a reason (dead/alignment, only reachable on a fault, needs input the harness cannot make). X is 100% with the list, not a percentage.

State today (Dec 15): condition 1 is ingested per row (GLEngine plain27 rows 0..198: 146 rows have a clean pair; see PROOF_LEDGER diff_evidence=AGREE-CTL-NOCOV). Condition 3 has NO data: the existing COVERAGE=1 mechanism (-finstrument-functions + COV_FILE) is function-entry only (Tools/userspace/test_coverage.py), it is whole-suite not per-fnfuzz-run, and no basic-block counter exists in any image or in fnfuzz. So the number of rows reaching VERIFIED-DIFFERENTIAL is 0.
Block-coverage options (not started, needs agreement): (a) PT_STEP single-step of the stock side inside fnfuzz and logging pcs per trial (stock code only, no rebuilt instrumentation, exact stock blocks); (b) unicorn replay of recorded trial states; (c) gcc -fprofile-arcs in the rebuilt corpus (measures rebuilt blocks, not stock).


## Trial-count rule (coordinator, Dec 15 10:50)
VERIFIED-DIFFERENTIAL additionally needs >= 50 informative trials per row on stock-vs-head (informative = not UNINF, not status 14), on top of: clean stock-copy control, differing rotated/wrong-address control, zero unexplained DIFF, 100% of stock-reachable blocks.
A row that meets everything else but has fewer trials is COVERED-LOW-TRIALS: not closed, not in the headline, reported on a second line ("including COVERED-LOW-TRIALS"). The runs manifest (runs.tsv column 18) records the trials per row of each run; the ledger uses the maximum over the run's AGREE entries as an upper bound of informative trials (UNINF rows are already excluded per row).
Run lengths: GLEngine plain27 12, ctx30 24, GA/VA coverage runs 100, hand rows 100, gldptr_imp/ctx solo 150.
