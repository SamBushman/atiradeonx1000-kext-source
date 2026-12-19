# Manual triage of callsig flagged rows (Dec 19, H)
Correction: first callsig run paired stock->head via ledger col12 (head_addr), which points into the LEGACY head image;
rerun pairs by head symbol name (+ c++filt demangle). After the fix: SAME 3 (GLDriver 520, GA 12, VA 24, glprog 955, GLEngine 1467),
flagged 103 (GLEngine 92: FPRCALLS 71 + FPRSHAPE 21; glprog 11 -> 4 FPRCALLS+7 FPRSHAPE), GLDriver 0 flagged, UNPAIRED GLDriver 24, glprog 16 (need follow-up; not triaged).
The 3 GLDriver rows of the first list (IRInst__restoreCounters, KhanPs__vslot21_appendRegisterBinding, disjointSetFindRoot) were mispairing artefacts: not flagged after correct pairing.
Method: dumpfn.py/callwin.py (side-by-side stock|head with import stubs named via indirect symtab).
## Verdicts (same value-flow at arg-class level; producer *expressions* not re-derived)
- glprog _glp_dtostr, CalculateLambda1D/2D/3D, InterpolatedNoise1D/2D/3D, Calculate1D/2D/3D, _PPCConstantsAndScratchInitialise: SAME.
  Same callee sequence stock vs head (libm _frexp/_round/_floor/_sqrt/_log2/_exp2/_pow, _pow_10(int r3), SmoothHermiteCurve/Interpolate/InterpolatedNoise (pointer args r3-r7 only), _PPCNoiseGeneratorInitialise r3=r29+0x360 as tail call b in head).
  Only difference: head spills the double into stack and loads r3,r4 (K&R shadow) before libm calls; libm callees read f1 only; frexp ptr in r5 in both. No internal callee takes FP args.
- GLEngine _glDepthRange_ListExec: SAME (f1=0(r4), f2=8(r4), callee _glDepthRange_Exec).
- GLEngine _glVertexAttrib3sARB_Exec (read fully), 4NubARB, 4ivARB: dispatch-pointer bctrl, f1..f4 built from the same int words (xoris/0x4330 conversion) in both; head adds stack double spills (0x38..0x4c) and r10/r0 shadow; r3..r8 unchanged. 4NubARB/4ivARB: lane mapping read for 3sARB only; others by pattern + they are differential-covered with callee args observed.
- GLEngine _glRotateXYZ_Comp (also in list): SAME class (libm f1 + shadows; _gleAddListItem r3 ctx,r4,r5=0x24).
No demotions. 
