# j430 typed-d rerun (fork H, Dec 28): h7_f430_d + same-spec repeat h7_f430_drep
Typed rerun (ret_need_exact2) of the Vertex*i/s_Exec + VertexAttrib*dv/fv_Exec rows: chunk-04 ledger/blocks and F spec 097023799 as j280_04, 200 trials, head 6a22a35c, rc 0 on all legs, md5 stable, addrchk 71 rows 0 mismatch.
D43: head.out / same.out / rot.out of run and repeat are BYTE-IDENTICAL (md5_run_vs_rep.txt).
Gates counted on DISTINCT trial ids (Exec ledger runs modes 0/1 with identical args): stock-normal distinct >= 20, rot both-normal distinct >= 20, blocks all hit. 37 PASS rows; 21 changed state (moved_21_rows.tsv: row, prior, new, stock-normal distinct,lines, rot both-normal distinct,lines, blocks, typed ret, trials distinct/lines). 16 PASS rows were already VERIFIED-DIFFERENTIAL.
Typed: 20 rows typed d (r3/f1 compared per exact2). _glViewport_Exec is typed v: exact2 says r3/f1 NOT defined for it (v N N), it is not on the RETURN-UNVERIFIED / dash-refuse lists, typedcheck ok: this one gain rests on a typed-v credit that the exact table permits.
No carried-over coverage, no D43-like stock difference (run == repeat).
