# UNCOVERED rows: why stock differs from its own byte copy, and a harness method that removes most of it (G5, Dec 15 2026)

Problem: for GLDriver `gldptr` ledgers the stock differs from its byte-identical copy on rz plain 8/13, rz NaN 7/13, ctx plain 11/12 rows (`evidence_glprogb7_plain_gldptr_dec15`). Those rows could not be judged.

## What the manipulations show (each a measured run, G5, `fnfuzz_F344b` or the solo build)
1. Both images sit in one process (stock at 0x1d1d000, copy at 0x2922000 in the two-image sweep): a wild read relative to the image or a pointer that depends on the loaded address sees different neighbours for the two. Single-process, no-handler gdb runs (`d_ctl/uncov/*`) confirm per row: `ConstantSlots__tryAddToRow` t26 reads base+0x2a7684 in the stock (past the stock image end 0x20e0dc) and base+0x2ab684 in the copy, both unmapped there; `gld_updateSampleCoverage` t30 stock faults at 0xa1f04ba4, the copy does not. (The first differing instruction per row was not traced further: not established beyond the address class.)
2. **New harness mode `FNFUZZ_SOLO=S|R`** (branch `fnfuzz-solo-mode`, 339346d6; `FNFUZZ_SOLO_OTHER=<files>`; `Tests/userspace/fnfuzz_solo_compare.py`): only ONE image is loaded in the process (stock, or copy / rebuilt), so a lone image gets the same load address whichever file it is, and the per-trial records of the two runs are compared offline (r3 ignored on void rows, as the harness does).
3. Pitfalls found by measurement, each fixed in the method:
   * **argv/env layout**: stock vs a copy loaded from a path of different length: 7 of 12 ctx rows differ; copy at a path of the same length (64 chars): 0 of 12 differ (1800 trials). argv[3] length alone moves `gld_createInternalTexture` r3 by 0x10 (117/150 trials). So every run of a comparison uses identical-length argv and environment strings (log-file tag, ledger name, image path).
   * **digest normalisation**: with only one image loaded, a random arena word lying between the stock's and the rebuilt's segment end was an "image address" in one run and a number in the other: 35-70 % of trials of every row differed. `FNFUZZ_SOLO_OTHER=<stock>,<rebuilt>` adds both files' segment ranges (at the lone image's base) to the normalised set in all runs.
4. Final runs `solo7` (same-length argv/env/paths; `solo7.sh`, `solo7_summary.txt`; rz plain 150, rz NaN 50, ctx plain 150 trials; ALARM 3 s): per row `stock_vs_copy_differ` (control, must be 0), `mismatch_differ` (copy with the ledger offsets rotated by one row, must be > 0), `stock_vs_rebuilt_differ` in `table.tsv`.

## Result (`table.tsv`)
* Control (stock vs its copy, solo): rz plain 12 of 13 rows 0 differ (`R300VMachineAssembler__transitionState` 1/150), rz NaN 13 of 13, ctx plain 7 of 12 (`Inst__foldChainedDest_001494dc` 2, `ConstantSlots__tryAddToRow` 2, `...tryAssignPair` 2, `...tryAssignSourceToBothHalves` 1, `...tryAssignSingle` 1, `R300SchedModel__vslot12` 1). Mismatch control: every row differs. **31 of 38 rows are now COVERED** (clean control + working mismatch); before: rz plain 5, rz NaN 6, ctx plain 1 of its rows were clean.
* **UNCOVERED, still**: the 7 rows above (1-2 of 150 control trials differ). Why the remainder differs is **not established** (a wild read whose target depends on something I did not equalise; not traced). They need a stronger method or stay UNCOVERED.
* **Rows where a clean control and 0 differ now allow "same as stock" for these trial sets** (random-argument domain only, not real callers): rz plain `arbParseExtendedSwizzleSelector`, `Program__markHwRegUsed`, `R520MachineAssembler__vslot61_selectForAlphaSource`; rz NaN `gld_applyAnisotropyOverride`, `recordRetargetDestination`, `IRInst__setOperandSourceRaw`, `IRInst__scaleByOutputScale`, `R300VMachineAssembler__vslot46_leaveLoop`; ctx plain `extvsEmitDot4`, `PackState__placeSourcesRecursive`. That is agreement on these random trials with a working mismatch control, not a proof of equivalence.
* **Covered rows that really differ** (control clean; counts rz plain/rz NaN/ctx; class of the differing trials):
  | row | differ | class | reading |
  |---|---|---|---|
  | `gld_fillCapsBlock` | 122 / 34 | digest, r3 000083f0 vs 00008837 | deliberate #8/#9/#16 per fork G (stage 5, g324-fix-lAddToTree), not re-derived here |
  | `gldValidatePointSize` | 48 / 15 | digest | trial 8 (non-solo run, recomputed): exactly the **#132 clamp** (halfwords ctx+0x1ccc/0x1cce, `evidence_glprogb7_rz_nan_ctx_dec15`); the other trials are **not individually checked** |
  | `arbfpFetchParameterValue` | 41 / 9 | r3 only (status, digest equal) | the dead-r3 reading is fork G's, not shown here |
  | `gld_texelBytes` rz NaN | 1 | r3 only | not established |
  | `gld_createInternalTexture` ctx | 3 | r3 only (0x01d00f80 vs 0) | not established |
  | `gldTextureFormatLookup` | 5 / 1 | digest | not established |
  | `gld_updateTextureUnitState` | 14 / 6 | digest | not established |
  | `gld_updateSampleCoverage` | 2 / 1 | digest | not established |
  | `gld_makeTextureResidentOrDelete` | 1 | digest | not established |
  | `gld_getTextureFormatInfo` | 2 | 1 status, 1 digest | not established |
  | `gld_emitDirtyStatePackets` ctx | 1 | digest | not established |
  | `ConstRecord__insertSwizzleVariants` | 5 / 2 | status (one image faults, the other not) | not established |
  | `Scheduler__assignFreshVirtualRegister` ctx | 4 | status | not established |
  | `R300VMachineAssembler__transitionState` rz NaN | 2 | status | not established (rz plain row UNCOVERED) |
  These are the genuine remaining stock-vs-rebuilt differences of the gldptr random-argument sweeps. "Not established" is not "defect": no row here has been traced to a cause except #132 trial 8.

## Corrections
* My earlier gdb reading of `gldValidatePointSize` t8 and every `rowdiag.sh` single-trial result used `FNFUZZ_ARENA_KB=512`; invalid (see `evidence_glprogb7_rz_nan_ctx_dec15`).
* In the first solo attempt (`solo5`, not kept) the differences were inflated by the normalisation pitfall above; only `solo7` numbers are used.

Not covered: gldptr imp ledgers, GLEngine/GA/VA/libGL (not run by F); rows of the glprog ledgers (their stock-copy controls were already clean, no solo run needed).
