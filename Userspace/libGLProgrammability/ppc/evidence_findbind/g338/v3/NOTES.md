# #338 v3 (bea55b33): FindAttribBindingLocationByName column lookups reuse the first probe Binding and walk the chain with operator=='s tests inline

All numbers below are measured on the v3 image (us_bea55b33), except where stated. fix-338 is built on fix-336 v5, so the image also carries the #336 v5 change.

* Gates (g338_v3.log, SPEC APPLIED on the Attrib row): no-match spec (glp_findbind_spec), glp_findattrib_hit_m, glp_findattrib_hit_n: stock vs v3 real PASS (0 differ, 600 trials), stock-copy control PASS, mismatch control FAIL (as required).
* Return values vs the current rebuilt (k325), 600 trials per spec (r338_v3.log): 0 of 600 differ on all three specs (no-match 600 x -1; hit_m / hit_n 472 x -1 + the real locations).
* Quiet bench, 128-bucket empty attribute table, miss zzz (fab338_v3.log, load 1.8-2.0): stock 0.454-0.471 us, v3 1.165-1.168 us = 2.5x (v2 1.38 = 2.95x, old 6.0 = 13x).
* Match / hit benches (r338_v3_bench.log, load 1.93 at start and end): direct match of an existing attribute (_bka3_m_1): v3 0.486-0.488 us vs stock 0.583-0.593 (not slower; old 0.466-0.473). Column-path hit (lookup m resolves to the first active column _bka3_m_1; stock returns -1 for it): stock 0.485-0.496, v3 0.882-0.895, old 2.94-2.96: the intended #15 work, 3.3x cheaper than before. An earlier run of the same benches at load 4.09 (r338_v3.log) gave the same ratios (v3 0.485/0.477 direct, 0.87 hit).
* MALLOCLOG (ml338_v3.log; per call, rebuilt counts halved as the log covers 2 runs): v3 miss/hit/_bka classes 2 malloc / 2 free = stock; old 26 / 12 / 2.
* image_function_diff v2 -> v3: 5 functions: FindAttribBindingLocationByName (#338 v3), FindClientUniformBindingLocationByName (#336 v5, carried), _InitCPP / fold / yy_try_NUL_trans (PIC shifts); 0 unexplained.
* Regression v3 vs v5 (regc/, 300 trials, 1.5 s watchdog): rz, ctx, imp rows identical to v5 except ctx Binding__CatName now lists an ND (stock disagrees with itself; it appears on older images too). FindAttrib rows (random-arena class, rebuilt st=10 on garbage tables) unchanged.
