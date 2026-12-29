# j501 _gleSetupOutOfLineDrawPointers numeric-only RUC evidence (Dec 29)
typed-i pair h7_f501_SetupOutOfLineDrawPointers_i_{a,b}: single launch per leg (a 00:56:44 pid 24284, b 01:00:14 pid 8483); head, same and rot .out byte-identical a/b. r3-only DT on 300/300 trials, every trial classified: st 0/0, digests equal; stock r3 = data-dependent leftover (280 distinct values, mostly 0xff...-style masks); head r3 = 0x8000 in 295, 0x4000 in 5.
typed-v pair is in evidence/run_specs/h7_f501_SetupOutOfLineDrawPointers_v_a (and _v_b byte-identical): 300 trials, stock-normal 300, rot both-normal 300 (partner _CheckInternalFormat's own rot count 7), 10/10 blocks, real/same DT 0.
Consumer audit: ../consumer_audit_PPUpdateProgram_SetupOOLDP_dec28/ (10 sites, every path writes r3 before any read).
