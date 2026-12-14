# Final glprog image us_119bd566 (g324-work-jt 119bd566 = 108004e8 + G's multi-exit edits), sbs md5 1b79f2b07e7b5d02c393304f7a114a80 - image diff (fork F, Dec 13)

Tools as in `../final_108004e8/NOTES.md` (image_diff_classify.py, image_shift_classify.py; the +-8 page window as described there).

| old image | differ (classifier) | real code (shift tool OTHER) | pure shift | OTHER by class |
|---|---|---|---|---|
| us_108004e8 | 6 | 4 | 1055 (0 unexplained lines) | MOVES 3, FRAME 3 (classifier, all 6) |
| us_a42e8658 | 148 | 133 | 1291 | MOVES 74, REGALLOC 32, SEMANTIC 12, FRAME 30 (classifier) |
| us_bea55b33 | 142 | 133 | 1297 | same |

* 108004e8 -> 119bd566: exactly the 4 real-code functions `_PPCRuntimeCompilerTestConditionRegisterAV` (156 -> 164 bytes), `_AddOpToJumpTable`, `_GetRegisterTypeInfo` (172 -> 176), `_EmulateOp`, plus 2 pure-shift functions (`TParseContext::addConstMatrixNode`, `TPPStreamCompiler::newParam`) = G's "4 functions + 2 pure shifts". `FindAttribBindingLocationByName` and `FindClientUniformBindingLocationByName` are not in the diff (instruction sequence identical to 108004e8, which is identical to the #338 v3 / #336 v6 images up to address shifts).
* a42e8658 / bea55b33 -> 119bd566: the real-code set shrinks by 2 versus 108004e8 (135 -> 133): `_AddOpToJumpTable` and `_EmulateOp` left it (their new code equals the old images again); none entered. The window lines are unchanged: 40 lines in 23 functions, 0 against 108004e8 (`window_only_lines_vs_a42e8658.tsv`).
