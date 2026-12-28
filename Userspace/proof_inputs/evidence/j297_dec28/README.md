j297 (F fam_gleng_extra_00 v2 spec 5a6918b0, GLEngine head 6a22a35c, typed i, 100 trials): 33 rows real DT, all r3-only (status+digest equal).
G consumer audit (rchain.py, G Dec 28 ~03:25): _glTexGend_Exec (part_031.c:2635) and _glTexGenf_Exec (part_031.c:2688) are void tail calls of
_glTexGen_Exec; r3 is the void callee's leftover; consumers (_glTexGend_CompExec/_glTexGenf_CompExec wrappers part_031.c:2644/2697, dispatch slots) SLOT-ONLY/overwritten
-> RETURN-UNCOMPARED-NO-CONSUMER (inclusive only). _glClearDepth_Exec (part_004.c:1775): void, callers SLOT-ONLY, r3 leftover;
it stays COVERED-CONTROLS-PENDING (G: audit does not replace its controls).
