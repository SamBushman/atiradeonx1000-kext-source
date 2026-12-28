# j410: typed-i diagnostic rerun of the 24 j408-held rows (NO CREDIT)
Run h7_f410_s24i: spec46 61dd5bb5, image 6a22a35c, ARENA_KB 256, 200 trials, ledger_24i (md5 d3913992; ret column v->i only), partner next row. DONE, rc 0/0/0, head.out/rot.out md5 stable x2, local == G5.
Coordinator ruling Dec 28: diagnostic only; no row is credited strict from this run (ret_need '-'); classification goes through G's consumer audit (RUC/D38).
Result (r3_diff_table.tsv): 20 rows show real r3 DT (D38 shape: rebuilt r3 = stock+0x7574 / ctx leftovers); 4 rows show 0 DT in 200 trials: ClearAccum_Comp, ProgramLocalParameter4fARB_Comp, TexGeniv_Comp, Vertex4d_Comp.
TexGend_Exec/_CompExec and TexGenf_Exec/_CompExec: DT 163/107/162/102 of 200, stay NOT-ESTABLISHED until G's audit. Partial-stock rows (MapVertexAttrib1dARB 141, PointSize 148, RasterPos2f 100, RasterPos3f 89 stock-normal) are expected from j408's stock faults.

## Update (coordinator Dec 28 ~12:20): 4 rows with 0 r3 DT credited strict
ClearAccum_Comp, ProgramLocalParameter4fARB_Comp, TexGeniv_Comp, Vertex4d_Comp pass every gate in this run (typed i): real DT 0, same-copy DT 0, stock-normal 200/200, rot both-normal 200/200, true-extent blocks 6/6, 6/6, 3/3, 6/6 hit, addrchk 0 mismatch; D43 same-spec cross-check against j408 (same spec46/image/arena): stock st, r3, digest and args identical on all 100 common trial ids. The other 20 rows stay diagnostic (r3 DT; G consumer audit).

## Annotation (coordinator Dec 28 ~12:25, G 593f0481d): what the 4 credits prove
The r3 of ClearAccum_Comp, ProgramLocalParameter4fARB_Comp, TexGeniv_Comp and Vertex4d_Comp is a constant leftover (0x50006a20) in both images, and ret_need is '-' for all four. The strict credit proves equality of that leftover, and the status/digest/block gates; it does NOT prove that a return value exists or is used. Do not cite these rows as verified returns.
