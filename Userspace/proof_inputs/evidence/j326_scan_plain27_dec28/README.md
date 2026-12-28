# j326 STACKFILL exposure scan, plain27 ledger (fork H, Dec 28)
Scan only: no ledger/credit change. Stock vs stockcopy (stock address both sides), GLEngine harness env LISTCTX/LISTUNINF/FLOATARGS, STACKFILL=0 vs 5a5a5a5a, 60 trials, 2654 rows (proof_h/gl/plain27.tsv), 4 legs (F0a/F0b/F5a/F5b), all rc 0. Evaluated with scan_eval.py (script and raw eval output here); 0 key mismatches.
Duration (coordinator question): 4 serial legs, each 1327 rows x 60 trials (~79.7k trials/leg at ~1 h/leg, started 04:55, finished 09:11).
Flagged rows (exposure to uninitialised stack): 10, listed in scan_eval_output.txt. Not classified here (G classifies).
