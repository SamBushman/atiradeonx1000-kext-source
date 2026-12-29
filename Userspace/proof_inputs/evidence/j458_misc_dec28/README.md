j458 (H, Dec 28): G's 9 misc GLEngine Exec rows, ledger 368e0237, blocks 0f3a6725, spec 84f5a44c, ARENA_KB=256, 300 trials, repeat h7_f458_mb byte-identical (head/same/rot). No st=99. NO row passes the gates, no state change, EVIDENCE ONLY:
- WindowPos3d/3dv/3fv: blocks 3/4 (one block unhit), rot DT 0 (rot both-normal 0); stock-normal 161/147/155.
- FlushRender: blocks 3/4 (20fd8 unhit), rot both-normal 0 (rot DT 157 but never both-normal).
- ProgramLocalParameter4fvARB/4fARB/4dARB: blocks 16/19 (3 unhit each), rot both-normal 0 (4dARB rot DT 50).
- ProgramLocalParameter4dvARB: blocks 16/19, rot both-normal 173 (>=20) but blocks fail.
- ConvolutionParameterfv: 25/25 blocks, stock-normal 300, rot DT 155 but rot both-normal 0 (distinct trials).
Real DT 0 and same-copy DT 0 on all nine. Needs ledgers with the unhit blocks reached and rot partners that are both-normal.
