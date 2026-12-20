# displacement-to-symbol normalisation (fork H, Dec 19 23:0x) — tool disp_norm.py
Old image = head3xx6 fuzz form, new image = head3xx7: GLDriver 1d30c6ac -> 20782dd9; glprog eb5673b6 -> 17b6fbb0 (sbs fuzz form of 076704cf).
For each 'displacement-only' function: equal length; every differing word must be a D-form displacement whose effective address (straight-line tracker over bcl/mflr/addis/addi/ori) resolves to the SAME (data symbol, offset) in both images' nm tables, or a direct b/bl/bc to the same callee symbol+offset; anything unresolved FAILS (no carry).
Result GLDriver: 16 of 18 IDENT-AFTER-NORMALISATION (carry); FAIL: Compiler__initStaticLocals (EA unresolved, size 1013 vs 1012 insns) and dyld_stub_binding_helper (stub, nm size 0).
Result glprog: 0 of 19 pass: the differing displacements are relative to registers loaded from memory (lwz r2,0x507c(r9) with r9 a pointer loaded from the data/non-lazy pointer table), which this tracker cannot resolve, so all 19 need rerun evidence on head3xx7 (inconclusive, not a finding of change).
Per-function results: dn_gld.tsv, dn_glprog.tsv (name size_old size_new ndiff_words nresolved verdict).
