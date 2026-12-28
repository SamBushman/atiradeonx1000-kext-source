# Audit of H's typed-i reruns rr10 / rr00 / rr01 (proof-ledger 9b48e4407, strict 2547 -> 2597)

Method: audit_run2.py (per-run gate recomputation from the raw head/same/rot outputs on the G5, GLEngine head 6a22a35c, true-extent blocks, ret/pc typing from sigdecl) on h7_rr10, h7_rr00, h7_rr01. Outputs: rr_dec27/audit_rr*.txt.

## Credits: PASS, matches H
rr10 10/21, rr00 26/46, rr01 16/46 rows pass all gates in my recomputation = H's eval_rr*.tsv exactly (0 verdict mismatches; 52 PASS rows, ret type i, head 0 DT, same 0 DT, rotboth >= 20, all true-extent blocks hit, stock-normal >= 20).

## r3-only DT rows (19) — inclusive, stay RETURN-UNCOMPARED
My consumer scanner (validated r3flow, control suite 36/36): all 16 CompExec/Comp rows (Accum, ActiveTexture, AlphaFunc, BlendEquation, BlendEquationSeparateEXT, BlendFunc, BlendFuncSeparate, Clear, Disable, Enable, PopAttrib, PushAttrib, VertexArrayParameteriEXT, ClipPlane, Color3d, ColorMaterial _CompExec) are SLOT-ONLY (no bl/b callers, 1 dispatch word).
_glRotateXYZ_Comp: callers _glRotated_CompExec / _glRotatef_CompExec overwrite r3; the two `b` tail-ins are _glRotatef_Comp and _glRotated_Comp, both SLOT-ONLY.
_glTexGend_Exec / _glTexGenf_Exec: only a `b` tail from _glTexGend/f_CompExec (SLOT-ONLY). No r3 reader anywhere -> inclusive.

## Convolution/Separable real status differences (not r3-only)
_gleConvolutionFilter1D 23/100, _gleConvolutionFilter2D 19/100, _gleSeparableFilter2D 12/100 (+1 st 11/14).
Tabulated (stock,rebuilt) status over the 100 head trials: 1D (0,0)x70 (14,0)x23 (14,14)x7; 2D (0,0)x72 (14,0)x19 (14,14)x9; Separable (0,0)x79 (14,0)x12 (14,14)x8 (11,14)x1.
- Status 14 is the harness watchdog (ualarm SIGALRM, default 300 ms, fnfuzz.c:756/864), not a function result.
- The difference is one-directional: stock hits the watchdog while rebuilt finishes; never the reverse. In every (14,0) trial the digest dg is EQUAL in both images (e.g. 1D trial 3, 2D trials 7/18/19, args with huge counts such as 3ffffff/1ffffff/10000000/4000000), i.e. the memory state the harness digests is identical; the stock simply runs longer than 300 ms (rebuilt -O2 finishes the same observable work faster).
- Classification: ARG-DOMAIN / WATCHDOG-TIMING difference (huge size arguments), not a semantic defect — UNCONFIRMED until a native long-watchdog rerun shows stock reaching status 0 with the same digest and r3. Requested of H: rerun these 3 rows (same ledger, SEEDOFF, 100 trials, head+same, true-extent blocks) with FNFUZZ_ALARM_US=20000000; expected: (14,0) pairs become (0,0) with equal dg; any pair that stays (14,x) or changes dg => real defect, tell me.
- Until then these 3 rows must stay uncredited (they fail the headDT gate, which is correct).
