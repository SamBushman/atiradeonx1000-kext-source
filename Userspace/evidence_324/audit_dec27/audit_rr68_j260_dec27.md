# Audit: GLEngine rr06/rr07/rr08 typed-i credits (proof-ledger 000ee6c3a) and j260 gen6 Compiler credits (9470c062e) — fork G, Dec 27

## rr06 / rr07 / rr08
audit_run2.py recomputation from the raw head/same/rot outs (G5 ~/rung3/gleng_pt/h7_rr06..08; image 6a22a35c): PASS 20 + 18 + 22 = **60**, matching H's 60 PASS rows (55 newly strict, 5 already strict). Tables: rr68_dec27/audit_rr0{6,7,8}.txt.
Head-DT rows in these runs: 34 names, all r3-only (equal st and dg). Consumer scan (vexit_scan.py): 32 SLOT-ONLY (inclusive candidates; CompExec/FlushExec/Exec), 2 CHAINED (`_glTexGend_Exec`, `_glTexGenf_Exec`: only a tail `b` from the SLOT-ONLY `*_CompExec`, as in audit_rr_dec27.md) -> all inclusive.

## j260 gen6 Compiler (Y1-Y5)
Recomputation (rr68_dec27/audit_j260.txt): PASS valueNumberForExpr (Y1, Y2, Y5; 12/12, rot both-normal 100), internFloatConstant (Y1 100, Y4 32; 11/11), internLaneExpr (Y2; 12/12), internPointer (Y5; 10/10) = 4 rows, matching H. valueNumbersRelatedByFields20 (Y3) and 28 (Y4) fail only rotboth=0 (13/13 blocks, head DT 0, same DT 0): not credited.
