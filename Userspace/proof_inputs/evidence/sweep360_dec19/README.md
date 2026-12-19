# #360 blind-spot analysis and class sweep (fork H, Dec 19)
- repify393_status_tally.txt: imp row 393 (_RepifyConstantLoopSimple, head355b, random args, 200 trials): stock/rebuilt status 135x10, 37x11, 28x14 - NO trial completes (200/200 fault or alarm in both images).
- repify393_block_hits.txt: blocks 97c10628..97c10640 (the constant-convert + _AddConstantParam call) hit in only 12 trials, each of which then faults inside the callee (garbage compileContext); the post-call blocks (97c106ac/b0: store of the returned table index) never reached with agreement.
- scan.sh/triage.py/*_flagged.tsv: gcc -Wdouble-promotion "when passing argument" over every corpus part (K&R/cast-unprototyped calls with float args), triaged by the callee definition's parameter type.
