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
