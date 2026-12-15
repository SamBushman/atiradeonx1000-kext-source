# glprog b7 imp plain and GLDriver gldptr .h: triage with controls (Dec 14-15, fork F)

Harness `fnfuzz_F344b`, `FNFUZZ_TRIALLOG_EVERY=20`, `ulimit -u 280`. Alarm: glprog imp plain and `gldptr_rz.h` plain/NaN ran at the default 0.3 s; `gldptr_ctx.h` plain / `gldptr_imp.h` plain and every control and rerun below at 3 s (or 30 s where stated). Files here: `diff_lines.txt` (summary + every DIFF line of each stage), `controls_and_rowdiag.txt` (status-14 reruns, GLDriver stock-copy control, single-trial reruns). G5 originals `~/rung3/fnf_F/d_seq2/`, `d_seq3/`, `d_ctl/`. Counts: chunk summaries cross-checked per chunk against `DIFF ` lines (all match; #346).

Images. glprog: stock `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib` (979,416 B, md5 7f9f4e4e29e7ec66dac4748872863b4b = md5.txt), rebuilt `us_b7f2a7aa/sbs`. GLDriver: stock `/Library/ATIRadeonX1000-Rebuilt/stock/gld_ATIRadeonX1000GLDriver` (4,361,232 B, md5 5d63b5e3d86e770daa6aee657bc784c2 = md5.txt; segments `__TEXT` 0, `__DATA` 0x1d9000, `__LINKEDIT` 0x1fd000+0x110dc = image end 0x20e0dc), rebuilt `gld_f7ee837f/gld_link/ATIRadeonX1000GLDriver_renamed` (2,700,716 B, md5 bb5744bd26f772082a7071faca75f7e5, image end 0x29b000). The installed images under /System are the rebuilt ones and were not used as stock.

## glprog imp plain (487 functions, 146,700 trials, 300 trials/row, alarm 0.3 s): RESULT FAIL, 65 differ

* 56 rows have status 14 on the first differing trial. Rerun alone at a 30 s alarm, 300 trials (`st14b/impplain14`): 56 functions, 16,800 trials, **0 differ, 0 ndtrials**. Resolved as 0.3 s watchdog artefact; not a pass of the 0.3 s run.
* 9 rows are not status 14: `GetSymbolTable` 37/300, `Binding__GetString` 43, `BindingTable__FindAttribBindingLocationByName` 27, `BindingTable__FindClientUniformBindingLocationByName` 9, `BindingTable__GetString` 1, `TGenericLinker__GetBindingTableString` 1, `TGenericLinker__getActiveUniform` 26, `TGenericLinker__getActiveAttrib` 38, `_glpDisassemble1Op` 4. All nine are in the typed-spec runs of `evidence_glprogb7_nan_dec14/RESULTS.md` (glp_binding/activeq/findbind/d1op, head image, 600 trials per row, 0 differ, stock-copy 0, mismatch flags): garbage-context artefacts on in-domain evidence. Agreement is for in-domain inputs only; whether real callers stay in domain is NOT established.

## GLDriver gldptr .h, head image f7ee837f (stock-vs-rebuilt, 150 trials plain, 50 NaN)

| stage | functions | differ | status 14 on first differing trial | non-14 |
|---|---|---|---|---|
| rz plain | 1,077 | 19 | 6 | 13 |
| rz NaN | 1,077 | 17 | 4 | 13 |
| ctx plain | 718 | 12 | 0 | 12 |
| imp plain | 94 | 0 | - | - (RESULT PASS, 17 uninformative; no control run for this stage, so it is not claimed as parity) |

* The 6 + 4 status-14 rows rerun alone at 30 s (150 / 50 trials): 0 differ, 0 ndtrials. Watchdog artefact.
* **Stock-vs-own-byte-copy control on the non-14 rows (3 s alarm, same trial counts):** rz plain 8 of 13 differ, rz NaN 7 of 13, ctx plain 11 of 12, with 0 ndtrials in all. A row whose stock differs from its own copy is **UNCOVERED**, never a pass and never a defect.
  * UNCOVERED rz plain: `gld_getTextureFormatInfo`, `gldTextureFormatLookup`, `arbParseExtendedSwizzleSelector`, `gld_updateSampleCoverage`, `ConstRecord__insertSwizzleVariants`, `Program__markHwRegUsed`, `R300VMachineAssembler__transitionState`, `R520MachineAssembler__vslot61_selectForAlphaSource`.
  * UNCOVERED rz NaN: `gld_applyAnisotropyOverride`, `gldTextureFormatLookup`, `recordRetargetDestination`, `gld_updateSampleCoverage`, `IRInst__setOperandSourceRaw`, `IRInst__scaleByOutputScale`, `R300VMachineAssembler__vslot46_leaveLoop`.
  * UNCOVERED ctx plain: `gld_emitDirtyStatePackets`, `extvsEmitDot4`, `ConstRecord__insertSwizzleVariants`, `Inst__foldChainedDest_001494dc`, `Scheduler__assignFreshVirtualRegister`, `PackState__placeSourcesRecursive`, `ConstantSlots__tryAddToRow`, `ConstantSlots__tryAssignSourceToBothHalves`, `ConstantSlots__tryAssignPair`, `ConstantSlots__tryAssignSingle`, `R300SchedModel__vslot12`.
  * Why the copy differs is not traced per row. A candidate: a wild index reads memory that depends on where the image sits (shown for `ConstantSlots__tryAddToRow` below, not for the others).
* **Rows whose stock-copy control is clean** (the only rows a stock-vs-rebuilt comparison can speak about): rz plain `gld_fillCapsBlock`, `gld_makeTextureResidentOrDelete`, `gldValidatePointSize`, `arbfpFetchParameterValue`, `gld_updateTextureUnitState`; rz NaN `gld_fillCapsBlock`, `gld_texelBytes`, `gldValidatePointSize`, `arbfpFetchParameterValue`, `gld_updateTextureUnitState`, `R300VMachineAssembler__transitionState`; ctx plain `gld_createInternalTexture`. None is claimed as passed: see the single-trial reruns.
* **Single-trial reruns of the first differing trial** (`FNFUZZ_ONE`/`ONERUN`, 3 s alarm; table in `controls_and_rowdiag.txt`):
  * Reproduce alone with a clean copy control: `gld_fillCapsBlock` (r3 000083f0 vs 00008837 in plain and NaN; the deliberate #8/#9, #16 difference as documented by fork G in its stage-5 evidence on g324-fix-lAddToTree, not re-derived here); `arbfpFetchParameterValue` NaN t6 (r3 50067790 vs 1a6e0002, digest equal; the dead-r3 reading is G's, not shown by me); `gldValidatePointSize` plain t8 (both images fault, KERN_PROTECTION_FAILURE at address 0x10, stock in the neighbourhood of `gldGetString`, rebuilt in `gldValidateViewportPolygonOffset` per gdb symbolisation; digests ace5d69a vs 79ea2989; the cause is NOT established, the documented #132 point-size clamp is only a candidate).
  * Do not reproduce alone (both images agree on the trial run alone, so the sweep difference depends on sweep state): `gld_makeTextureResidentOrDelete`, `gld_updateTextureUnitState`, `gld_texelBytes`, `R300VMachineAssembler__transitionState` (NaN t12), `gld_createInternalTexture` -> NOT ESTABLISHED.
  * `ConstantSlots__tryAddToRow` ctx t26 (UNCOVERED by the copy control): stock faults reading 0x01f75fc4; with load base 0x1d1d000 that is image offset 0x258fc4, beyond the stock image end 0x20e0dc and inside the rebuilt image (end 0x29b000): same mechanism fork G proved for `ConstantSlots__tryAssignPair` (larger rebuilt `__LINKEDIT`). Layout artefact, not a defect finding.
* **No classification from G for these rows** (fork G's g324-fix-lAddToTree evidence): `R300VMachineAssembler__transitionState`, `gld_texelBytes`, `Compiler__findInScopes40c` (a status-14 row, 0 differ at 30 s) and the other new rows are listed here as not established / UNCOVERED, not mapped.

## Not established / not covered
* Behaviour outside the typed domains; real-caller domains.
* The UNCOVERED rows above and the not-reproduced-alone rows.
* gldptr imp plain: PASS without a copy/mismatch control; not counted as parity.
* ctx NaN / imp NaN: see `evidence_glprogb7_nan_dec14/`. Row 221 (#343) is UNCOVERED throughout.
