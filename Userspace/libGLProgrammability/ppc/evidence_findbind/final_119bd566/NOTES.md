# Final glprog image us_119bd566 (g324-work-jt 119bd566 = 108004e8 + G's multi-exit edits), sbs md5 1b79f2b07e7b5d02c393304f7a114a80 - image diff (fork F, Dec 13)

Tools as in `../final_108004e8/NOTES.md` (image_diff_classify.py, image_shift_classify.py; the +-8 page window as described there).

| old image | differ (classifier) | real code (shift tool OTHER) | pure shift | OTHER by class |
|---|---|---|---|---|
| us_108004e8 | 6 | 4 | 1055 (0 unexplained lines) | MOVES 3, FRAME 3 (classifier, all 6) |
| us_a42e8658 | 148 | 133 | 1291 | MOVES 74, REGALLOC 32, SEMANTIC 12, FRAME 30 (classifier) |
| us_bea55b33 | 142 | 133 | 1297 | same |

* 108004e8 -> 119bd566: exactly the 4 real-code functions `_PPCRuntimeCompilerTestConditionRegisterAV` (156 -> 164 bytes), `_AddOpToJumpTable`, `_GetRegisterTypeInfo` (172 -> 176), `_EmulateOp`, plus 2 pure-shift functions (`TParseContext::addConstMatrixNode`, `TPPStreamCompiler::newParam`) = G's "4 functions + 2 pure shifts". `FindAttribBindingLocationByName` and `FindClientUniformBindingLocationByName` are not in the diff (instruction sequence identical to 108004e8, which is identical to the #338 v3 / #336 v6 images up to address shifts).
* a42e8658 / bea55b33 -> 119bd566: the real-code set shrinks by 2 versus 108004e8 (135 -> 133): `_AddOpToJumpTable` and `_EmulateOp` left it (their new code equals the old images again); none entered. The window lines are unchanged: 40 lines in 23 functions, 0 against 108004e8 (`window_only_lines_vs_a42e8658.tsv`).

## #336 criterion 3, the `gl_` early return: MALLOCLOG measured on 119bd566 (Dec 13 18:13)

Run 1 of `mlog336` printed an EMPTY block for `gl_x`: the awk summary only iterated over images that had at least one malloc after the table build, so a path with zero allocations printed nothing (not a missing run: `ctl3/mlog336_gl_x.txt` held 920 stock / 1840 rebuilt table-build MLOG lines and 100 / 200 MLOGSTART markers). The script now prints a line for every image that ran trials (`mlog336_v5.sh`, `for(i in st)`); the first run's output is kept as `mlog_run1_awk_hides_zero_blocks.log`.
Rerun (stock and rebuilt, 100 trials, graph spec `ml_gl_x.txt` = utab table + looked-up name `gl_x`; `mlog336.log`):
| lookup | image | trials | malloc (per trial) | free non-null (per trial) | live bytes |
|---|---|---|---|---|---|
| zzz (miss) | rebuilt R / stock S | 200 / 100 | 3.00 / 3.00 | 3.00 / 3.00 | 0 / 0 |
| **gl_x** | rebuilt R / stock S | 200 / 100 | **0.00 / 0.00** | **0.00 / 0.00** | 0 / 0 |
| mvp | R / S | 200 / 100 | 2.29 / 2.29 | 2.29 / 2.29 | 0 / 0 |
| br | R / S | 200 / 100 | 2.00 / 2.00 | 2.00 / 2.00 | 0 / 0 |
Why 0 and not a leak: in `BindingTable__FindClientUniformBindingLocationByName` the `gl_` test (and `str == NULL`) is the outer `if`; `operator_new(0x38)` (the probe) is inside it, so on the `gl_` path no probe exists and nothing is allocated or freed; every path that creates the probe ends at the common `__ZN7BindingD1Ev(probe); __ZdlPv(probe)` (zzz/mvp/br: equal malloc and free counts, 0 live bytes). The `operator_new` returning NULL path cannot be exercised by the harness.

## Per-criterion tables on us_119bd566 (gates: final336.sh / final338.sh run Dec 13 17:54-18:20, G5 load 3.0-4.5; benchmarks NOT yet run: finalbench.sh waits for load < 2.0)

Logs in this directory: `g336.log`, `g336_controls.log`, `long2.log`, `mlog336.log`, `mlogLong.log`, `g338.log`, `mlog338.log`, `returns338.log`, `offsets336.txt`, `offsets338.txt` (ledgers retargeted from `nm` of the image by `mkub.sh`; run 1 on 108004e8 with stale offsets was void and is kept apart).

### #336 FindClientUniformBindingLocationByName
| # | literal criterion | measured on 119bd566 | status |
|---|---|---|---|
| 1 | same results as today: return values and lookup class identical to the current rebuilt on the utab spec, 600 trials; column order, names, `[0]` repeat, stop at first hit unchanged | **Stock and BOTH rebuilt images (old k325 and new 119bd566) differ on the same 106 suffix-class seeds (intended #15 behaviour); "same as today" therefore means vs the old rebuilt only, not vs stock.** Returned r3 per seed (RLOG), new vs old k325 rebuilt: 0 differing seeds of 600. Against the stock both images return a different r3 on the SAME 106 seeds (`sdiff_old.txt` = `sdiff_new.txt`, byte-identical: stock 0xffffffff, rebuilt 0), all 106 of class suffix (UTABCLS): the intended #15 column hit (`m4._bk3c1` / `m4._bk2c0` / `ar2[0]._bk2c0` present, name looked up without suffix); the other 494 seeds (match, retry, miss) agree with the stock. The fnfuzz row class is `v` (r3 not compared), so the harness reports `0 differ` for stock vs new (digest, status equal) and counts the 106 only through the RLOG r3 pairs; old k325 vs stock: 333 DT lines = 227 digest-only + 106 r3 | MET on this spec (column order beyond the two m4 columns present in the spec is not exercised by a trial; unchanged column code was read in v6/NOTES.md) |
| 2 | miss path <= 3x stock (<= 3 us/call); match and retry not slower than stock | NOT MEASURED on this image (load 3.8-4.5, finalbench.sh pending). Last quiet numbers (v6 image us_a42e8658, same function bytes): 4-bucket ratio 2.3x, see v6/NOTES.md | OPEN |
| 3 | malloc/free per miss about 3/3 (+-1), live bytes 0; probe released on every exit path incl. the gl_ early return; lengths bound-1, bound, bound+1 and longer identical | MALLOCLOG after table build, rebuilt R vs stock S: zzz 3.00/3.00 vs 3.00/3.00; mvp 2.29/2.29 vs 2.29/2.29; br 2.00/2.00 vs 2.00/2.00; **gl_x 0.00/0.00 vs 0.00/0.00** (no probe is created before the gl_ return, measured, see section above); live bytes 0 in all. Name lengths 116, 117, 118, 200, 501, 502, 600, 1000: stock vs new PASS (0 differ) each, and 3.00 malloc / 3.00 free per trial on both images, live 0 (v6 has no length bound at all: no name buffer is built) | MET (operator_new NULL path not exercisable) |
| 4 | no-match spec 0 differ vs stock; stock-copy control 0 differ; mismatch control differs | weak no-match spec (`glp_findbind_spec.txt`): stock vs new 0 differ / 600, PASS; utab spec stock vs new 0 differ / 600, PASS; stock-copy control (utab, ledger = stock addresses, image = copy of the stock): 0 differ / 1200 trials, PASS; mismatch control (rebuilt column of the other row): 2 rows differ (79/600 and 600/600), FAIL as required | MET |

### #338 FindAttribBindingLocationByName
| # | literal criterion | measured on 119bd566 | status |
|---|---|---|---|
| 1 | behaviour byte-identical: recursion order C 2..4 x J 0..3 (outer J, inner C), same column names, first hit wins, same return values; `_bka` prefix test unchanged | returned r3 per seed, new vs the current rebuilt k325 (`glp_findbind_spec`, `glp_findattrib_hit_m`, `glp_findattrib_hit_n`, 600 trials each; `returns338.log`): 0 differing seeds of 600 in each of the three specs. Code: the function is instruction-identical (sequence, lengths) to the #338 v3 image us_bea55b33 (`image_function_diff` final vs bea55b33: `FindAttribBindingLocationByName` not listed; 108004e8 -> 119bd566: not listed) | MET for these specs; column order/first-hit are exercised only as far as hit_m/hit_n place columns (not re-derived here) |
| 2 | miss path <= 3x stock on a 128-bucket table; match not slower than stock | NOT MEASURED on this image (finalbench.sh waits for load < 2.0; load 3.8-4.5). v3 image numbers (us_bea55b33, quiet load 1.9) are in g338/v3/NOTES.md | OPEN |
| 3 | malloc/free per miss about the stock's (+-1 per lookup), live bytes 0; probe released on every exit path | MALLOCLOG after table build (`mlog338.log`, 100 trials x 2): miss 2.00 malloc / 2.00 free per call rebuilt vs 2.00 / 2.00 stock; hit 2.00/2.00 vs 2.00/2.00; `_bka` name 2.00/2.00 vs 2.00/2.00 (equal malloc and free counts: net 0 blocks). Live bytes MEASURED on this image from the same MALLOCLOG (sum of malloc sizes minus sum of sizes of freed blocks, `mlog338_live_{miss,hit,bka}.txt`, 400 malloc + 400 free per image per class): miss 12000 B malloc / 12000 B freed, live 0, 0 blocks (rebuilt R and stock S identical); hit 11600/11600, live 0; `_bka` name 13200/13200, live 0 | MET (counts and bytes measured) |
| 4 | glp_findbind_spec SPEC APPLIED 0 differ vs stock; stock-copy control 0 differ; mismatch control differs; return values equal to the current rebuilt for 600 trials | `glp_findbind_spec`: stock vs new 0 differ / 600 PASS (`SPEC ... APPLIED`), stock-copy 0 differ PASS, mismatch ledger 2 rows differ FAIL; same three results for `glp_findattrib_hit_m` and `glp_findattrib_hit_n`; r3 new vs old: 0/600 for all three | MET |
Offsets used (from `nm`): FindAttrib 0x417f0, FindClientUniform 0x42370, anchor `_AddAtom` 0xdce0 (`offsets338.txt`).
