# glprog displacement-only carry, H verification (Dec 19 23:2x)
G checker v2 (commit f0601ef3, Userspace/evidence_324/head3xx7/glprog_disp/run.sh). H reran it independently (only TMPDIR changed): real run 1651 words, 4 UNRESOLVED (yylex 1, TIntermAggregate::compileNode 3).
Negative controls, all added EA-DIFF words: _eval +4 (1), MergeCompilers 0x43108 +8 (1), GetString 0x4de28 -4 (1), --perturb-slot _eval (4). (v1 failed H's two extra controls; v1 superseded.)
17 functions carry, basis 'displacement normalisation v2 (G tool, H-verified)' (glprog_disp_v2_carry.tsv); none holds a JT-SEEDED word (all 57 are in yylex and TIntermAggregate::compileNode, both rerun).
Rerun on head3xx7: yylex, TIntermAggregate::compileNode + the 4 non-displacement rows.

## head3xx7 rerun notes (H, Dec 20)
- row_table_gld_va_h7.tsv: per-row verdicts for the head3xx7 GLDriver/VA reruns (j80 solo legs + j81 coverage); 3 rows pass every gate (gld_h7_rz), 21 do not (reason per row).
- j86 (Compiler__initStaticLocals, F guard-zero method d41dad19) pokes the 253 guard words with gset: that is FORCED-ARM-DATA-POKE (own scoreboard line, inclusive only, never strict). Row stays NOT-ESTABLISHED for strict unless the arms are reached without poking.
