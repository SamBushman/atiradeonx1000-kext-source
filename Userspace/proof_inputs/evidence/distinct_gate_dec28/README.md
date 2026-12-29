# Distinct-trial gate (coordinator ruling Dec 28; fork H)
Every gate threshold (stock-normal >=20, rot both-normal >=20, the >=50-trial rule) counts DISTINCT trial ids; two modes (0/1) with identical args are one trial. Key = (trial id, args); a key counts as normal only if every line of it is.
Tools (Tools/userspace/gle_eval_distinct/): distinct_eval.py (`--selftest` has a synthetic duplicate-mode case), gle_eval.py (gates now use distinct counts; last column prints the line counts; the line-counting original is kept as gle_eval_lines_dec28.py), distinct_audit.py (lists run rows whose line gates pass but distinct gates fail).
Generator: low_distinct_runs.tsv (corpus, function, run, detail) -> that run's credit for the row is refused and the row gets COVERED-LOW-TRIALS unless another run closes it.
Audit (all corpora with archived head.out.txt/rot.out.txt: GLEngine, GLDriver, libGLProgrammability, VA, GA; strict GLEngine rows 1124 all have archived data; 24 strict rows have mode-duplicating lines in some run):
  run-row | current state | trials l/d | stock-normal l/d | rot both-normal l/d
  h7_f433a_02 _glOrtho_Exec | VERIFIED-DIFFERENTIAL | 200/100 | 122/61 | 20/10   -> demoted to COVERED-LOW-TRIALS (state_moves.tsv)
  gleng_rr_g1_b12 _glePolyArea | NOT-ESTABLISHED | 200/100 | 26/13 | 0/0 (no rot)  (already not credited)
  gleng_h7_gle _gleMap1ColordLoad | NOT-ESTABLISHED | 200/100 | 38/19 | 0/0 (no rot) (already not credited)
No other run row fails a distinct gate. GLDriver, libGLProgrammability, VA, GA: 0 flagged. _glMapGrid1_ListExec (20/20): lines == distinct (100 trials, one mode), unchanged. Other 20-39 credits (e.g. _glVertexAttrib3svARB_ListExec 20/20) have lines == distinct and keep passing.
Rerun for the demoted row: j440_ortho_more (300 trials, equal-length-tag pair h7_f440_oa/ob, distinct counts to be taken with the new gle_eval.py).
