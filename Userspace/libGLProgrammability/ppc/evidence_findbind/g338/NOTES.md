# #338 evidence (BindingTable__FindAttribBindingLocationByName)

Image sha in the logs: a1e84f3c (v2) = the same source as fix-338 HEAD after the rebase onto fix-336 (commit ids changed, tree identical).

* g338_v1_partial.log: v1 (87eef49d) 600/600 digest differ (r3 equal): v1 called operator_new(0x38) a second time after deleting the first probe; free is a no-op in the harness, so one extra 0x38 heap block per miss.
* g338_v2c.log: v2 gates. No-match spec (glp_findbind_spec), hit_m, hit_n: real PASS (0 differ, SPEC APPLIED), copy control PASS, mismatch control FAIL (as required).
* ml338.log + MALLOCLOG: per call (stock 2 mallocs/2 frees on miss, hit and _bka classes): old k325 miss 26, hit 12, bka 2; v1 miss 3, hit 3, bka 2; v2 miss 2, hit 2, bka 2 (rebuilt counts are 2 runs per trial: divide the log's R totals by 2).
* fab338.log: 128-bucket empty table, miss 'zzz': stock 0.47 us, old 6.0-7.6 us (12.7-16x), v1 1.35-1.37 (2.9x), v2 1.40 (2.96x). Machine load 4.7 during the run (another job and F13 running): repeat when quiet.
* image_function_diff_v4_vs_v2.txt: 8 functions differ v4 -> v2: FindAttribBindingLocationByName (the change) + 7 whose code lies after it and moved by -272 bytes: PIC-relative addis/lwz displacement shifts (nm: text symbols after it -272, data symbols +0; addConstStruct r13-relative lwz 0xcc -> 0x1dc is the same -272 in the other direction).
