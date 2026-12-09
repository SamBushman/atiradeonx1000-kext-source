# #318 root cause and fix (Dec 9)

Root cause: `Inst__mergeSplatSourceInsts_001621c8` (stock 0x1621c8, called from `Inst__collapseIntoExtraSourceDispatch` in the Fudo/Khan PS peephole `rewrite` pass) merges a MOV and its extra-source MOV into one MAD `src*A + B`. When exactly one of the two carries an output scale (inst scale -1, inst2 scale 0 in q8), the constant lanes B taken from the unscaled instruction were multiplied by the other instruction's scale (q8: lane x .5 became .25), and in the inst2-scaled case the scale vector A was masked by `inst`'s dest lanes instead of `inst1`'s. Stock has the same defect (reproduced on stock and rebuilt before the fix). Diagnosis: option sweep (GLD_COMP_OFF 26/27/28 fix q8), per-call skip of the FudoPs peephole chain (only `collapseIntoExtraSourceDispatch` fixes it), then a print of the merge inputs (scaleI=-1 scaleI2=0, litB[0]=0.25 where 0.5 expected). Diagnostics lived only in a private worktree and are not in the tree.

Fix: Userspace/ATIRadeonX1000GLDriver/ppc/part_044.c: B lanes use the unscaled constants; A lanes use inst1's dest select.

Verification (rebuilt image gld_4dc73147 on G5, redirect harness):
- glsl_probe_fixed.txt: q4,q8 = 128,128,32 (were 64,64,32); q1-q3,q5-q7,q9 unchanged; new rows q318-f2/f6/f10/e11/r38 pass; no WRONG/MISMATCH rows in 254.
- glsl_px_matrix_fixed.txt: 112 shader variants, 104 of 105 checkable cases correct; the previously wrong f2,f6,f7,f8,f10,f12,r38,r65,r71,e11,e15,q8 are fixed. r7 still wrong: separate defect in the ValueKey literal/temp-copy path (new issue).
- gl_feature_suite_summary.tsv: 86 programs, 0 non-zero exit, 0 fail-lines.
- difftest covers the kext only (unchanged). fnfuzz has no dynamic coverage of this function (test_coverage.tsv: indirect call; trace_diff census FAULT/FAULT), so no fnfuzz parity row exists; the stock-vs-rebuilt difference here is the intended fix.
