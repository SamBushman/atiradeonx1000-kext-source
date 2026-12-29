# H CFG-complete consumer audit of r3 after calls to _gleDrawArraysSyncState (Dec 29)
Images: stock GLEngine 02f4a2854a95be1f2853baeb99ae22b3, head 6a22a35c55f91e4cd1e4fb8a4831b442. Scripts cfg_r3.py and sites_scan.py as in consumer_audit_PPUpdateProgram_SetupOOLDP_dec28 (same method).
Reference scan: stock _gleDrawArraysSyncState 0x4500c: 3 direct refs, all bl (0x44814, 0x45940, 0xa6da0); head 0x483c0: 3 direct refs, all bl (0x49588, 0x49d64, 0xb9b24); no aligned word equals either start (stock_scan.txt, head_scan.txt). 3 call sites per image, 6 total.
Result per site: every CFG path from the return address reaches a WRITE of r3 (li r3,0x10 / li r3,8 / addi r3,r2,0x40 in stock; li r3,0x10 / li r3,8 / mullw r3,r29,r22 in head) after 3-6 instructions, before any READ; 0 READ, 0 blr, 0 bctr, 0 unresolved (grep of cfg_stock.txt / cfg_head.txt for READ|UNRESOLVED|INDIRECT|RETURNED = 0 hits).
Conclusion: no consumer of the returned r3 at any of the 6 call sites (3 per image).

# Run summary (Dec 29)
typed-i pair h7_f501_DrawArraysSyncState_i_{a,b}: single launch per leg (a 01:10:10 pid 1267, b 01:13:25 pid 5169); head, same and rot .out byte-identical a/b. r3-only DT 300/300, st 0/0, digests equal; stock r3 = 0 in 192, ctx in 108; head r3 = ctx+0x200 (0x50001200) in 300/300 (every trial classified).
typed-v pair h7_f501_DrawArraysSyncState_v_{a,b} in evidence/run_specs/: 300 trials, stock-normal 300, rot both-normal 300 (partner _CheckInternalFormat's own rot count 8), 42/42 blocks, real/same DT 0.
