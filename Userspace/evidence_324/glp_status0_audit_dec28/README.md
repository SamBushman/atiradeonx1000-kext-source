# glprog status-0 audit (fork G, Dec 28) - audit of Userspace/proof_inputs/evidence/glp_status0_reaudit_dec28 (H, 81538e0c7)
- g_status0_scan.py: independent parser (own regexp) over every fnf_F/d_*/{out/,}<row>.{real,sc,rot}.out on the G5. audit_all_complete.tsv: the COMPLETE scan (all 220 d_* dirs, 1310 rows; last dir d_validc). Columns: dir,row,trials_real,real_DT,real_stock0,sc_trials,sc_DT,rot_trials,rot_DT,rot_both0,rot_stock0,mtime.
- (a) all 88 VD FAIL entries of H's table reproduce exactly (trials, real DT, stock-normal, same-copy DT, rot DT, rot both-normal).
- (b) names38_summary.tsv: per distinct VD-FAIL row: number of dirs holding it, dirs passing the status-0 rule (trials>=50, real DT 0, stock-normal>=20, sc DT 0, rot DT trials>=20, rot both-normal>=20), dirs passing the original gate (real/sc DT 0, rot DT>0), best dir. 10 of 38 pass in dirs H's glob (d_*/out) did not read (d_h4_P2r2, d_h4_P2r3, d_h4_P2s: outs in the dir root; the h4P2s outs are also in Userspace/proof_inputs/evidence/glprog_h4P2s_dec19/).
- stock-normal-0 rows: specs/ holds all 7 (rev 2 pool model = gset SRD_a7b7ba1c &NCTD as in F nc_pastr.spec); getPosition/newTemporary are UNVERIFIED models. None natively run.
- Original gates (runs.tsv notes): 'rot discriminates' (rotated control differs) with real/same-copy DT 0; p46 additionally target block hit; cu354 >=1 stock-normal trial. The status-0 rule (rot both-normal>=20, stock-normal>=20) is the later gle_eval.py rule.

## FINAL (Dec 28 ~07:00)
- Scan complete (the earlier "partial" was already the whole set). names38_summary.tsv columns: row, #dirs holding it, status-0-passing dir, #dirs passing the original gate, best dir, best stock-normal, best rot both-normal.
- 10 rows pass the status-0 rule in dirs H's glob missed (P2r2/P2r3/P2s): see table.
- 21 rows: rot both-normal <20 in every dir (not a gate violation under the original gate; they fail only the later rule). Rerun on head with specs that reach normal paths.
- 7 rows: stock-normal 0: specs/ (all 7, not natively run; getPosition/newTemporary models unverified).
- p46/cu354 raw-out search dropped per coordinator (H reruns on head).
