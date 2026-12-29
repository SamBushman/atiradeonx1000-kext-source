# j547: _BlockAddSuccessor RUC pair (fork H, G5 Dec 29 07:40 done)

Inputs (G, evidence_324/blockadd_ruc_dec29, commit 761feb91f): ledger_succ_i 7db41090, ledger_succ_v 2a23a9ab, blocks_succ bb506de8, spec_blockadd_g1 97c64a1a. Binary fnfuzz_stubfn_cov17 c6c4a6f9. Run image sbs 17b6fbb0 = head of record 076704cf except LC_ID_DYLIB (byte-verified by H: 202 differing bytes, all <0x548). Stock 7f9f4e4e. Tags glp_blockadd_{i,v}_{a,b}, 300 trials, head+same+rot, one launch.

**Head address: ad290 (stock 97c0b054).** An earlier H scan used a9470, a stale address from an older head; that explains its "zero direct refs". Head nm: Successor ad290, Predecessor ad840, Blockify ad330; addrchk 0 mismatch vs 17b6fbb0.

Results (gle_eval.txt):
- typed i: stock-normal 300/300, real DT 171, same DT 0, blocks 6/6. All 171 DTs: st 0/0, digests equal, r3 stock-head = 4n (n in 1,2,3,6,21).
- typed v (numeric-only; retchk refuses typed v for this row, ran as numeric-only RUC): real DT 0, same 0, blocks 6/6.
- rot partners _regEqualsFunction / __gnu_cxxeq...: both-normal 300 / 31, real DT 0; Successor's own rot DT 300 (control separates).
- a/b: head/same/rot outputs byte-identical for typed i and typed v.

Consumer audit (H, CFG-complete; tools consumer_audit_PPUpdateProgram_SetupOOLDP_dec28/sites_scan.py, cfg_r3.py): stock Successor refs 97c0afd8, 97c0b02c (bl in _Blockify), 97c0b0f0 (Predecessor tail b); r3 killed on all paths except one path at 97c0b02c returning into _Blockify's return, whose only caller 97c07bb8 (via stub 97c22e00) kills r3 on all 5 paths. Lazy slot 0xa7b7cbe0 is loaded only by stub 0x97c23180 (pair 97c2318c/94, base 97c23188); stub has 0 direct refs and 0 data words: unused. Head has the same three refs and no slot/stub. Predecessor has no callers. Caveat: 1552 indirect branches (bctr/bctrl) exist in the image; no data word equals any entry address, but run-time-computed addresses are not ruled out. G found no BlockAdd string in other images.

G independent audit of j547 (G5 Dec 29 07:50): PASS, nothing to fix (inputs/images/binary pins match; a/b byte-identical; typed i 171/300 r3-only, stock-head = 4(count+1) for the spec counts {0,1,2,5,20}, n distribution 1:40 2:32 3:35 6:31 21:33; typed v 0 DT; rot control discriminates).
