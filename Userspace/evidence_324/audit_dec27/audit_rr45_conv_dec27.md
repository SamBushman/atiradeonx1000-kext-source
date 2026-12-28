# Audit: rr04/rr05 typed-i credits (proof-ledger 5adcf4872) and Convolution/Separable r3 consumer chain (fork G, Dec 27)

## rr04 / rr05
audit_run2.py recomputation from raw head/same/rot outs (G5 ~/rung3/gleng_pt/h7_rr04, h7_rr05; image 6a22a35c): rr04 13 PASS, rr05 19 PASS = 32 rows (H: 13 + 19; strict 2640->2671 = +31, so one row is already credited elsewhere or overlaps: H to name it). Every head DT line in both runs (all `_*_CompExec`/`_glRotateXYZ_Comp` rows) is r3-only (equal st and dg) and these slot-only rows are inclusive as established in audit_rr_dec27.md. Tables: rr45_dec27/audit_rr0{4,5}.txt.

## Convolution/Separable r3 consumer chain (the r3-only part of j242)
_gleConvolutionFilter1D/2D, _gleSeparableFilter2D are `void` in the corpus source. Callers: only the `_gl*_Exec` wrappers, which are returned by (a) `_glCopyConvolutionFilter1D/2D_Exec` (bl, returned), (b) ListExec (r3 overwritten, `li r3,N`) and (c) CompExec (tail `b`, SLOT-ONLY). `_glCopyConvolutionFilter1D/2D_Exec` are likewise overwritten at ListExec and tail-entered from SLOT-ONLY CompExec. Full chain resolved (rr45_dec27/conv3*.json via vexit_scan.py): no r3 reader anywhere -> the r3-only DT trials are inclusive (RETURN-UNCOMPARED candidates). The status-14 trials are a separate question (stock vs rebuilt run time; j259 timed run pending); the rows stay uncredited.
