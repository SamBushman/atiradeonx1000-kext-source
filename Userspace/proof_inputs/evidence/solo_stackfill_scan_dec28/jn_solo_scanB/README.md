# jn_solo_scanB result (G5 Dec 28 13:30; DONE, listing md5 stable x2, all 64 files match G5 md5)
216 row-sides scanned (108 rows, stock and head), 4 row-sides flagged = 2 rows, flagged identically on STOCK and HEAD:
- gld_drawPixelsAtRasterPos: legs F5 and Ff differ, first example (trial 18, mode 0); stock-normal 63/100, fill-differing trials 16.
- vsDisassemble: legs F5 and Ff differ, first example (trial 92, mode 0); stock-normal 10/100 (low coverage), fill-differing trials 2.
Both flag on the stock image as well, so the exposure is stock-side stack-fill sensitivity, not rebuilt-only (classification is G's).
Low coverage (<20 stock-normal of 100): 45 rows (coverage.tsv, column stock_normal). Controls (injected, gld_isStampRetired) flag on both sides (see ../controls).
Wording: 0 flags on the other rows means "no exposure at fills 00000000/5a5a5a5a/ffffffff, 100 trials", NOT clean. No f1 check in the solo harness; no stock-twice ND check.

## G's classification (message to H, Dec 28; stack-slot source NOT resolved yet)
Both flags are stock-origin uninit exposure reproduced faithfully by the rebuilt image (rebuilt == stock at every fill; fill-dependence identical): gld_drawPixelsAtRasterPos trial 18 = fault-type change (st 10 at F0, 11 at F5/Ff; r3 0, digest identical), vsDisassemble trial 92 = st 14 on all fills, digest differs across fills but rebuilt==stock at each. No rebuilt action, no ledger change. G is tracing the uninit slot deeper in the callee chain.

## Coordinator D42 closure rule applied (Dec 28 13:5x)
Both flagged rows are currently strict (VERIFIED-DIFFERENTIAL): gld_drawPixelsAtRasterPos (credit gldptr_rz.tsv 9830c3f1 + fork H Dec 15 dir300 many-trial run), vsDisassemble (credit gldptr_rz.tsv + fork H Dec 19 GLDriver ret-type rerun gld6/solo_rt, j20 coverage 150 trials). Both flag on STOCK and HEAD sides identically; rebuilt == stock on every trial under every fill (DT lines 0 under F0/F5/Ff): stock-origin uninit exposure (D42-class), not rebuilt-only. Table: flagged_rows_fill_table.txt.
Rule: DEVIATION-TESTED unless stock-normal >= 20 under both fills with DT 0.
- gld_drawPixelsAtRasterPos: stock-normal 63 (F0), 66 (F5), 66 (Ff), DT 0 -> rule satisfied, STAYS strict (disclosed: stock status differs between fills on 8/100 trials, r3 on 3/100; the flagged trials fault differently, st 10 vs 11).
- vsDisassemble: stock-normal 10/100 under every fill (< 20) -> DEVIATION-TESTED (D42-class), inclusive only, never strict.
