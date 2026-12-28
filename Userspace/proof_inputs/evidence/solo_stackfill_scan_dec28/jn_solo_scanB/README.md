# jn_solo_scanB result (G5 Dec 28 13:30; DONE, listing md5 stable x2, all 64 files match G5 md5)
216 row-sides scanned (108 rows, stock and head), 4 row-sides flagged = 2 rows, flagged identically on STOCK and HEAD:
- gld_drawPixelsAtRasterPos: legs F5 and Ff differ, first example (trial 18, mode 0); stock-normal 63/100, fill-differing trials 16.
- vsDisassemble: legs F5 and Ff differ, first example (trial 92, mode 0); stock-normal 10/100 (low coverage), fill-differing trials 2.
Both flag on the stock image as well, so the exposure is stock-side stack-fill sensitivity, not rebuilt-only (classification is G's).
Low coverage (<20 stock-normal of 100): 45 rows (coverage.tsv, column stock_normal). Controls (injected, gld_isStampRetired) flag on both sides (see ../controls).
Wording: 0 flags on the other rows means "no exposure at fills 00000000/5a5a5a5a/ffffffff, 100 trials", NOT clean. No f1 check in the solo harness; no stock-twice ND check.

## G's classification (message to H, Dec 28; stack-slot source NOT resolved yet)
Both flags are stock-origin uninit exposure reproduced faithfully by the rebuilt image (rebuilt == stock at every fill; fill-dependence identical): gld_drawPixelsAtRasterPos trial 18 = fault-type change (st 10 at F0, 11 at F5/Ff; r3 0, digest identical), vsDisassemble trial 92 = st 14 on all fills, digest differs across fills but rebuilt==stock at each. No rebuilt action, no ledger change. G is tracing the uninit slot deeper in the callee chain.
