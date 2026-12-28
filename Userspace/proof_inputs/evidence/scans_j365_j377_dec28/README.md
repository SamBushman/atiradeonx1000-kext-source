Scans/evidence (fork H, Dec 28), no ledger change.
- j367 (GLDriver j123 rows, SEEDOFF 12000, fill ffffffff): 77 rows, 0 flagged. j368/j375/j377 (GA 7 rows, VA 10 rows, seeds 8800/9900/11000): 0 flagged each (scan_eval_ga_va_vd.txt).
- j365 (GLDriver vd_rz_h6 / vd_ctx_h6 STACKFILL scan) is INVALID: the job script copied stockcopy to the wrong directory (dlopen image not found, 0 rows scanned). Fixed and requeued as j386.
- j366 (ARENA_KB 160/224/288, GenLists and GenVertexArraysEXT, plain vs COVBLOCKS, same seeds; arena366_compare.txt): stock status and r3 equal 100/100 at every size; stock digest equal in 88-92/100 (8-12 trials differ), so the D43 digest sensitivity persists at all arena sizes; stock-normal 14-23 of 100 (GenLists 22/14/15, GenVertexArraysEXT 20/23/20).
- j374 (SEEDOFF 15000) and j376 (SEEDOFF 18000), GLDriver j123 rows: 77 rows scanned, 0 flagged each (scan_eval_374_376.txt). j386 (corrected vd scan) is still running.
