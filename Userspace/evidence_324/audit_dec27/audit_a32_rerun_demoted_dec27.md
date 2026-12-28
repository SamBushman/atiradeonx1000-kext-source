# Audit: 32 GLEngine rows demoted to G for real DT on typed-i rerun (rerun_gate_failures_dec27, bucket A) — fork G, Dec 27

Tool: audit_dec27/rchain.py (recursive consumer chain: tail-in and "returned" callers recurse into the containing ledger function, window 3000 steps; terminal = SLOT-ONLY / overwritten / READ / CALL-LIVE / NO-REFS). Output: a32_dec27/a32_chain.txt.

## 31 rows: RETURN-UNCOMPARED-NO-CONSUMER (inclusive)
All terminals are SLOT-ONLY (dispatch-table slot only, same basis as the 17 rr2 and 34 rr06-08 rows) or overwritten; no READ, no CALL-LIVE, no NO-REFS:
_glBlendEquation_Exec, _glBlendFuncSeparate_Exec, _glCompressedTexImage1D_Exec, _glCompressedTexSubImage1D_Exec, _glLogicOp_Exec, _glMapGrid2d_Exec, _glShadeModel_Exec, _glTexGeni_Exec, _glTexGeniv_Exec, _glVertexAttrib{1s,1sv,2s,2sv,3s,3sv,4Nbv,4Niv,4Nsv,4Nuiv,4bv,4iv,4s,4sv,4uiv}ARB_Exec, _glWeight{fv,sv,ubv,uiv,usv}ARB_Exec (also reached through _glArrayElement_Exec -> CompExec/NoopExec, SLOT-ONLY), _gleGetSeparableFilter (-> _glGetSeparableFilter_Exec SLOT-ONLY), _gleInvertMatrices (all callers via _gleUpdateMatrixFunc -> Copy*/Get* _Exec ... overwritten/SLOT-ONLY; the two `_glGetTexLevelParameter{f,i}v_Exec_body` NO-REFS hits are the label +4 of the real entries 0x9dbf8/0x46194 which resolve INCLUSIVE).
This closes the earlier `_gleInvertMatrices` UNRESOLVED.
Condition: each row's rerun DT must be r3-only (H's dtclass says so, 31/32).

## _gleImagingPackData (stock d2860, rebuilt edde0): real DT, NOT inclusive
Rerun xrr2g04: head DT 100/100: stock st=10 (SIGBUS) in all 100, rebuilt st=0 r3=0x500; same-copy stock st=10/14 flips (trial 1: st=14 on the copy, st=10 on head), digest differs in most trials. Ledger shape `nniiiiiin`.
Static comparison stock vs rebuilt (this function, _gleImagingUnpackData, _gleConvolutionFilter1D): argument setup, stack-arg slot 0x38, 12-arg PackSettings call, the 0x50..0x84 operation struct (src addr, row bytes, convert A/B, dst addr, dst row bytes, convert A/B, mode 2, flags, mask 5, width, height) are field-for-field identical (rebuilt at -8 offset); procEnd byte outside the struct in both; flags neg/srwi == (x!=0). No defect found in these bodies. The stock-only fault therefore comes from a callee or state (ctx arg 'n').
