# #314: display-list compile of the rebuilt GLEngine (Dec 6)
## Symptom
`gl.displaylist.compile_100tri` 1.144-1.154x stock (stock 46.77 us, rebuilt 53.5-54.0 us), all other display-list/immediate metrics fine after #313.
## Where the time goes (`Tests/userspace/perf_gl_displaylist_phases.c`, us per iteration, 3000 iterations, same kext)
| phase | stock | rebuilt, plain -O2 (g313a) | rebuilt, part_005/006/032 with the flags below (g313d) |
|---|---|---|---|
| glGenLists+glNewList | 1.75 | 1.84 | 1.80 |
| 500 recorded items | 19.41 | 21.05 | 19.47 |
| glEndList | 27.77 | 33.64 | 28.77 |
| glDeleteLists | 0.51 | 0.55 | 0.55 |
| compile total | 48.89 | 56.52 | 50.04 |
`sample` profile (`~/g5logs/final_eval/dec06_313/{stock,rebuilt}.sample.txt`, self-time samples): `_gleOptimizeDisplayList` 82 -> 106, `_EstablishVertexFormat` 80 -> 88, `gliCompDispatchTable` 17 -> 22, `_gleAddListItem` 185 -> 128 (faster), `szone_free` 16 -> 32. glEndList (the optimiser over 500 items) is 5.9 of the 7.6 us gap. `_glVertex2f_Comp`, `_glBegin_Comp`, `_glEnd_Comp`: equivalent code.
## Code-shape numbers (instructions / register moves / stores / nops; stock from `fnf_237/gleng_stock_tV.dis`)
`_gleOptimizeDisplayList` stock 2471 / 73 / 445 / 0, rebuilt plain 2940 / 165 / 494 / 103, rebuilt with flags 2840 / 158 / 469 / 102; `_EstablishVertexFormat` 299 / 368 / 364; `_gleAddListItem` saves r26..r31 in the stock, r23..r31 plain, r26..r31 with the flags. The instruction count does NOT predict the speed (2840 vs 2471 and still within 2 % of stock); it is not usable as a gate.
## Experiments (glEndList us; base 33.6, stock 27.8; relink of the parts with changed flags via `~/rung3/g313_variant.sh`)
* part_006 only: -Os 30.7, -fno-tree-pre 30.1, -fno-gcse 30.5, -fno-schedule-insns 31.0, -fno-ivopts 30.4, -fno-tree-dominator-opts 30.2, -O1 30.4.
* alignment only on part_006 (same instructions plus padding): -falign-functions=32 33.6, =64 32.4, -falign-loops=16 33.5, -falign-jumps=16 33.6, `-falign-functions=32 -falign-loops=16 -falign-labels=8` 30.2: layout alone moves glEndList by up to 3.4 us.
* tuning: -mtune=7450 compile total 52.2, -mtune=750 66.2, G5/power4 56.0/56.1, common 54.8.
* parts 005+006+032 together: -fno-tree-pre 51.4, -fno-tree-pre -fno-tree-dominator-opts 49.6-50.0, + -mtune=7450 51.8, -fno-tree-pre -mtune=7450 51.1, -Os 66.5 (compile totals). Flags do not compound.
## Perturbation test (the chosen flags, an unrelated earlier part recompiled with other flags / alignments so everything after it shifts)
none 49.60, part_002 -falign-functions=64 49.67, part_001 -falign-functions=32 -falign-labels=16 49.26, part_003 -fno-schedule-insns2 49.76, part_004 -falign-functions=128 49.31 (compile total us; stock 48.9): spread 0.5 us (1 %), the gain does not depend on where the parts sit.
## Change
`Tools/userspace/build_gleng_image.sh`: `LINK_OPT_ALT_FILES='part_005 part_006 part_032'`, `LINK_OPT_ALT='-O2 -fno-tree-pre -fno-tree-dominator-opts -mtune=970'` (the per-part flag mechanism of link_corpus.py from #212; override with `LINK_OPT_ALT_FILES=` empty). The regression gate is the existing `gl.displaylist.compile_100tri` metric of `perf_gl_pipeline` (it found this) plus the phase program for diagnosis; a build that loses the flags shows as 1.14-1.15x again.
## Verification (image `gleng_g313d`, official build path)
glperf (3 interleaved visits, KU + g313d, `dec06_313/glperf_g313d`): compile_100tri 1.018 (46.74 vs 47.58), replay 1.018, immediate.draw_100tri 1.000, tricount.100/1000/5000/20000 = 1.006 / 0.974 / 0.954 / 1.009; perf_gl_features no crash. Two REGRESSION rows are the documented bistable metric (`gl.lighting.onelight` 40 vs 125 us flip) and `gl.statechange.program.alternate_x10` (stock itself bimodal 178 / 255 us; the same 1.516 appears on the image WITHOUT these flags): filed separately as #315.
GL feature suite (84): verdict columns identical to the previous run, 0 outputs differ (ignoring redirect-log lines).
## Parity of the flag change (fnfuzz, the 179 functions of part_005/006/032: 146 plain27 rows, 36 ctx30, 7 imp3 (interposer); 1000 trials each; control = the SAME sources at the old flags, image g313c; candidate = g313d; stock = Apple's GLEngine)
| ledger | control g313c | candidate g313d |
|---|---|---|
| plain27 (146 fns) | 55 differ, 21 uninformative | 54 differ, 21 uninformative |
| ctx30 (36 fns) | 0 differ, 17 uninformative, PASS | 0 differ, 17 uninformative, PASS |
| imp3 (7 fns) | 1 differ (`_glGenLists_Exec`) | 1 differ (`_glGenLists_Exec`) |
Set comparison of the differing function names (full outputs `~/g5logs/final_eval/dec06_313/fz2/{c,d}.*.out`): NO function differs only in the candidate; the only name in the control and not in the candidate is `_glClear_Comp` (1 trial of 1000, random pointer args `911abc3f 40000000 50018ea0`: stock faulted with status 10, rebuilt returned 0 with the same digest = layout-dependent harness noise, not a behavioural difference). The shared differing names are the known plain-ledger class on the list compilers (`*_Comp`, `*_CompExec`: returned list-item pointer / arena digest differ because the plain harness is not the right one for them; run33 of `EVIDENCE_fnfuzz.md` records 48-49 such names), present identically with the old flags, so the flags change nothing the harness can see. Not run: a soak on this image (the Dec 4 soak was on 401ab1c7).
