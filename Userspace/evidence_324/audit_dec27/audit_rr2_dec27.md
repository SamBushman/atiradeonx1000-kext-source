# Audit of H's rr2 GLEngine chunks 00-03 (proof-ledger 86314edbc, "72 PASS typed-i rows")
Method as audit_rr_dec27.md: audit_run2.py recomputation from raw head/same/rot outs (G5 ~/rung3/gleng_pt/h7_rr2_gle00..03, image 6a22a35c), true-extent blocks, typed ret/pc.

## Credits
PASS rows recomputed: gle00 11, gle01 20, gle02 22, gle03 19 = **72**, matching H's 72. (Per-row tables: rr2_dec27/audit_gle0*.txt.)

## Non-credited rows with head DT (18 rows, all r3-only)
Head DT lines in all 18 have equal st and dg and differ only in r3 (checked per line): ShadeModel, BlendEquation, BlendFuncSeparate (gle01), LogicOp, MapGrid2d, CompressedTexImage1D, CompressedTexSubImage1D (gle02), TexGeni, TexGeniv, Weight{s,f,d,ub,us,ui}vARB, VertexAttrib1s/2sARB (gle03) and _gleInvertMatrices (gle01, 64/100).
Consumer scan (vexit_scan, no swallow; rr2_dec27/r3only18_scan.tsv + chain18.json):
- 17 `_Exec` rows tail-in only from `*_CompExec` (17 rows, all SLOT-ONLY) or are overwritten at bl callers (ListExec `li r3,N`; `_glArrayElement_Exec` overwritten) -> inclusive RETURN-UNCOMPARED candidates.
- `_gleInvertMatrices` (0x48e78): sole caller `_gleUpdateMatrixFunc` 0x7ef0; r3 not read on the first paths (7ef4-7f38, 7f94-7fbc, 7f40/7f50 overwrite) but the scanner hit window-end, so it is **UNRESOLVED**, not claimed inclusive.
