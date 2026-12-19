# GLEngine plain27 picture, head 11fe9981, GLEngine image md5 3b8fd50237597d654ac73577a2e6cf29 (fork G, Dec 18; data: G5 ~/rung3/gleng_rerun_11fe9981_all/)
Identity gate IDENTITY OK (stock copy /Users/bushmas/rung3/gleng_fz/GLEngine_stockcopy, rebuilt gleng_11fe9981/gleng_link/GLEngine_rebuilt).
Head run (plain27_head.out, 2654 ledger rows, 100 trials each, 267100 trials, rc 0): 6 DIFF, 204 UNINF (every trial ends in a signal in both images), 0 nondeterministic, 3 rows with discarded trials (stock disagreed with itself). The 213 rows (6 + 204 + 3) are excluded from the controls.
Controls on the remaining 2441 rows (245600 trials each): same-copy (stock vs byte copy) 0 differ, 4 UNINF, 0 nondeterministic, RESULT PASS; rot 1945 differ, RESULT FAIL = discriminating. Both rc 0.
The 6 head DIFF rows (this run has 6, not 17; I do not have a 17-row list from this run):
| row | trials differing | class (source) |
|---|---|---|
| _glePreInitTOC | 100/100 | return register only: stock function is void, r3 0x50001000 vs 0x80000000, digest equal (EVIDENCE_fnfuzz.md section 1) |
| _glGetHistogramParameterfv_Exec | 100/100 | stack-residue slot on the error path (stock 0x48(r1), rebuilt 0x40(r1)) + r3 (EVIDENCE section 7); same family as #350 imp3 residue class |
| _glGetMinmaxParameterfv_Exec | 100/100 | same as Histogram (section 7) |
| _glUniformMatrix4fvARB_Comp | 23/100 | deliberate #310 fix: stock 0x30 per matrix vs rebuilt 0x40, write cursor differs by (count-1)*0x10 (EVIDENCE plain27 note, comp_check_nov30) |
| _glUniformMatrix4fvARB_CompExec | 4/100 | inherits the Comp difference; trial 21 stock fault (st=10) vs rebuilt completes: stock list-record overflow consistent, NOT established |
| _gleColorSubTable | 1/100 (trial 52) | UNCLASSIFIED: stock st=0, rebuilt st=14 (SIGALRM); not re-run with a longer alarm or repeated, so load-induced timeout vs real difference is not established |
UNINF counts: head 204, same-copy control 4 (rot 0 because rot rows differ). The UNINF rows have no informative trial and are not closed by this run.
Not run by me on head 11fe9981: ctx30 controls (earlier ctx30_352 files from the head-352 session exist in gleng_352/, controls not re-run on this head); imp3 controls: default rot done earlier, same-copy for all 185 rows with the stock table is running now (started 22:29:49).
