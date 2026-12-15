# #324 criteria table, sources f7ee837f (branch g324-fix-lAddToTree), G5 Dec 14 16:45

Valid-run rule applied to every number below: run started with `ulimit -u 280`, patched fnfuzz (`fnfuzz_F344` or `fnfuzz_F344b`), ended rc=0, no FATAL line (`relaunch_log_1520.txt`, `relaunch/log.txt`; runs of 08:18-09:21 and anything before the 12:36 hard reset are excluded: `proc_cap_note.md`). "Same outputs" is stated from the suites only. Images: heads gld_f7ee837f, us_f7ee837fall; twins (COVERAGE=1) gld_5916002aall, us_5916002aall (glprog/GA/VA), us_75008275all (libGL, all 897 functions excluded). Open at this time: `gld_rz_m` (running), GLEngine head/twin (not built).

## Criterion 1 - "Every function in `r3_live_ret_candidates.tsv` is classified: fixed (returns the stock's r3 value on every path), or recorded as void-by-evidence (no stock caller reads r3 and it is not an exported entry point, or the exported function's stock r3 is shown to be incidental)."
| item | status |
|---|---|
| glprog list (`r3_live_ret_candidates.tsv`) | **NOT MET literally.** Dec 11 triage `classification_all439.tsv`: 37 void-by-evidence, 16 external with no reader, 212 callers ignore r3 but exported/data-referenced (indirect readers not excluded), 174 NOT ESTABLISHED; after the v15-v18 fixes `other_corpora/SUMMARY.md` records 125 glprog rows still SKIP (72 NONE_READ, 38 INDIRECT_ONLY, 15 TAILCALLED_ONLY). Each remaining row is "not established". |
| rows classified by this fork's runs | arbfpFetchParameterValue: void-by-evidence (callers 0x87870, 0xb14a8, F's 22.17); gld_updateInverseMatrix: f1 dead (callers 0xaa3a0, 0xab520); ildisPrintDestinationOperand: void, all 14 stock callers overwrite r3 (no source edit); outputScaleFromExponent: wild index (proof in Stage 3); vsdisFormatFloat: harness artifact, proven by guard A/B. |
| other corpora | the file lists glprog only; GLEngine/GLDriver/GA/VA/libGL candidates are not in it (`other_corpora/SUMMARY.md`: GLDriver 1493+47 rows, GLEngine 2070, VA 31, GA 6, libGL 25 with dry-run dispositions, not fixed or classified here) - "not established" |

## Criterion 2 - "`fix_identity_ret.py` applied to GLEngine, GLDriver, GA, VA, libGL with fnfuzz/ctxfuzz unchanged (0 new differences) and difftest pass count reported."
| corpus | fix_identity_ret applied | fnfuzz on head f7ee837f, stock vs rebuilt | difftest pass count |
|---|---|---|---|
| GLDriver | 50 functions | rows with DIFF classified in Stages 3-6: deliberate (fillCapsBlock #8/#9/#16), wild-index/layout/harness artifacts (proven for tryAssignPair, updateSampleCoverage, vsdisFormatFloat; class-level for the table rows), **candidate defect #347** (psnDumpPixelShader), **not established**: gld_emitDirtyStatePackets, updateSampleCoverage trial 1 digest, psnProgramToDecoded, applyPbuffer / TextureFormatLookup table end | **not reported by this fork (not run): not established** |
| VA | 4 functions | 0 differ (rz 35, ctx 11, imp 35 functions) | not run |
| GA | 0 | 0 differ (rz 11, ctx 13, imp 22) | not run |
| libGL | 0 | 0 differ; **0 of 890 imp rows have a live trial; rz row uninformative**: not established | not run |
| GLEngine | 0 | **not built / not run: UNCOVERED** | not run |
"0 new differences" is therefore NOT shown literally for GLDriver (open: #347 and the not-established rows above).

## Criterion 3 - "A COVERAGE=1 image of each corpus runs its differential suite with the same outputs as the non-instrumented image."
| corpus | suites run on head and twin | same outputs | coverage / exclusion |
|---|---|---|---|
| glprog | GLSL newsh 79/79, 141 141/141 (v_longident crashes in both: stock's bug), 403 403/403 head-vs-twin; glprog_test 78 parses 0 diff; interp_emulator 0 diff (31 of 39 run); interp_noise 3349/3349; gpfz fnfuzz plain/ctx/imp/rz | yes for every suite except gpfz rz: twin `_pow_10` differs 12/12 (head 0): known #324 register-luck class, ledger typed `i`, hook clobbers r3. gpfz plain/ctx/imp twin DIFF names = head's after the st=14 reruns (0 differ at 30 s) | 6 functions excluded; entered 942 of 1933 (48.9% of instrumented, 48.7% of whole) **from the fnfuzz jobs only; the suite runs wrote no COV_FILE: suite coverage UNCOVERED**; glprog twin row of Stage 2 (1378/2045) belonged to the superseded twin |
| GLDriver | gld_test; fnfuzz gldret/gld/gldptr ctx, rz, imp | differences head vs twin: gldret_rz twin-only ildisPrintDestinationOperand (void, hook clobbers r3) and outputScaleFromExponent (wild index); gld_imp twin `_gldCreateBuffer` (st=14, 0 differ at 30 s: not a difference); gld_rz_m pending | 121 excluded (forwarded-register rule), 2558 of 4473 entered (58.8% of instrumented 4352, 57.2% of whole) |
| GA | ga_test, ga_probe_test, fnfuzz rz/ctx/imp | yes (all 0 differ) | 0 excluded, 34 of 46 (73.9%) |
| VA | va_test, va_create_test, fnfuzz rz/ctx/imp | yes | 0 excluded, 74 of 88 (84.1%) |
| libGL | fnfuzz rz/ctx/imp, `libgl_dispatch_test` (888 entry points, scrubbed and unscrubbed) | 0 differing positions after excluding all 897 functions; **the twin has no instrumentation in libGL, so this is a near-self-comparison**; fnfuzz rows almost all uninformative (0 of 890 exercised) | all 897 excluded; head dispatch run calls 888 of 888 entry points |
| GLEngine | - | **UNCOVERED: no head/twin build or sweep run (`gleng_wholeimage_sweep.sh` not started)** | - |

## Every "not established" / UNCOVERED row
1. Criterion 1: glprog 125 rows (after v18) and all other-corpus candidates.
2. Criterion 2: difftest pass counts (not run); GLEngine (not built); #347 psnDumpPixelShader/scDumpPixelProgramPsn (candidate defect, root cause not isolated); gld_emitDirtyStatePackets (sweep-state dependent); gld_updateSampleCoverage trial 1 and psnProgramToDecoded arena digests (mechanism not traced); table end of textureFormatTable; gpfz imp 10 libstdc++ rows (import trace hash only).
3. Criterion 3: GLEngine; glprog suite coverage of the current twin; libGL twin has no instrumentation (all excluded); GLSL execution equivalence of the #23/#26 programs (text compared only); libGL imp/rz exercised rows 0; stock-vs-head parity of the real callers' bounds for vsdisFormatFloat's outText.
