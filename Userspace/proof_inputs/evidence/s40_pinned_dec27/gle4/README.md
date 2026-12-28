Pinned GLEngine 4 (j194, plain no spec, fresh SEEDOFF 7000, 100 trials, head+same+rot, image 6a22a35c, Dec10 ledgers remapped by nm, ret i):
_glDepthRange_CompExec PASS (all gates: real 0, same 0, stock-normal 100, rot 100/100, 2/2 blocks) = reproduces.
_gleEvalDomain1Coord PASS (real 0, stock-normal 39, rotboth 39, 12/12 blocks) = reproduces.
_glMapGrid1d_CompExec: real DT 100/100 with rotboth 0 -> r3 difference of the CompExec tail class (void-leftover D38-wider candidate) and rot control not both-normal; plain no-spec mode; original credit mode g11_plain27 typed v -> not reproduced as strict in plain; classification via G consumer audit.
_gleSwitchToNonRevertRenderer: stock-normal 0, 2/31 blocks in plain ctx; original credit was gleng_ctx30 (ctx30 mode) -> needs the original ctx30 mode; NOT reproduced in plain.

## CORRECTION Dec 27 (H): _gleSwitchToNonRevertRenderer ctx result INVALID
The ctx ledger used for j194 (and j200) typed the row's signature `p`; the original gleng_ctx30 ledger (g11_ctx30 / ctx30_changed.tsv) has signature `n`. With `p` every trial faults in both images (stock-normal 0, 2/31 blocks), so the "stock-normal 0, 2/31" finding says nothing about the original credit. Rerun with signature `n` in the original ctx30 mode: job j218_gle_ctx30_snr2 (queued first).
