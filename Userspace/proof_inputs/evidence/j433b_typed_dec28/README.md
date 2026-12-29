# j433b typed rerun (fork H, Dec 28): h7_f433b_297 + same-spec repeat h7_f433b_297rep

Typed rerun (RETNEED=ret_need_exact2.tsv, retchk.py --fix) of the h7_f297_00 ledger / blocks / spec (specs28/fam_gleng_extra_00.spec, rot=next), 100 trials, GLEngine head 6a22a35c.
Both runs DONE, rc 0/0/0/0, md5 stable on two reads, local == G5. addrchk: 81 rows, 0 mismatch (md5 6a22a35c).
D43: head.out / same.out / rot.out of the run and the repeat are BYTE-IDENTICAL (md5_run_vs_rep.txt), so stock status/r3/digest/args are identical per trial id. Tags differ by 3 characters (h7_f433b_297 vs ...rep); no argv-length dependence appears here.
36 PASS rows (eval_g433b.tsv). 35 were already VERIFIED-DIFFERENTIAL or RUC (unchanged). One state change:
  _glScissor_ListExec  NO-EVIDENCE -> VERIFIED-DIFFERENTIAL  (typed i; stock-normal 100, rot both-normal 100, blocks 2/2, real DT 0, same DT 0). It was in return_dash_refuse.tsv.
_glVertexAttrib2fARB_Exec / _glVertexAttrib3fARB_Exec (RUC) PASS (rot both-normal 60 / 27) and stay RUC: no change.
Run dir note: the generator's current-head exemption needs addrchk.txt, head/same/rot.legs and spec.txt inside runs/<run>/; they are included.
