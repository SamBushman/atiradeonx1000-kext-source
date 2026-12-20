# 31 deref-hold rows after G withdrew the VOID verdicts (commit 7be406f3), fork H Dec 20
Rule (coordinator): RESTORE when the credited native per-trial run has >= 20 trials in which every true-extent block, including the blocks after the stock dereference, was entered (covout per seed vs gl_blocks true extent) and position 1 of the run ledger is typed p or i (n positions never receive an arena pointer); else DEREF-HOLD until j143 (p-typed, F real-object spec) closes it under the normal gates.
per_row.tsv: 20 rows with per-trial credit (runs gleng_lx_sn, rr_g1/rr_g3/p2_10 b12). 16 RESTORED (13 lx_sn rows typed ip: 25 to 42 full-block trials; CopyColorTable 21, MapGrid2 20, EvalMesh2 21 typed i: 20 or 21 full-block trials). 4 HELD (p2_10 n-typed rows: 0 to 2 full-block trials).
11 rows have no per-trial credit (only plain27, one trial per block recorded in covout): HELD.
Restored rows are exempt from the deref ingest gate through deref_restore.tsv; the gate stays for every other row and new runs.

## CFG check of the 16 restored rows (coordinator follow-up, fork H Dec 20)
Every restored row has exactly 2 true-extent blocks; the stock deref pc lies in the entry block (entry < pc < second block), with no branch instruction between the function entry and the deref pc, so the deref is on every path and the post-deref block is reachable only past it. 0 mismatches of 16 (entry block starts equal the function entry; per-row table printed in the H report).
## j143 (p-typed F spec fam_deref31 5a882b1a, run gleng_h7_deref31, 100 trials)
18 of 31 rows PASS the normal gates (real DT 0, same-copy 0, stock-normal>=20, rot DT>=20 and both-normal>=20, all true blocks hit by the row own call). Of the 15 held rows, 5 close: _glEvalCoord2dv_Exec, _glNormal3iv_Exec, _gleTransformModelviewBlend, _gleMultiVtxTextureCoordGenNormalSTR, _gleVtxTextureCoordGenNormalSTR. 10 stay DEREF-HOLD (rot control never both-normal or blocks missing).
