# #324 F13 on final image us_119bd566 (sbs md5 1b79f2b07e7b5d02c393304f7a114a80), branch g324-work-jt 119bd566

Chain A = the 47 batch rows (ledgers led_*_f2), chain B = the 107 earlier-round functions (led3_*_f2). `ctl_stock` = stock-copy control (col4 = col3, must be 0 differ); `ctl_rot` = rotated control (col4 rotated one row, must differ). 'discarded' = trials where the stock's two runs disagreed (NDSUM).

| chain | run | functions | trials | differ | uninformative | stock-ND | discarded | result |
|---|---|---|---|---|---|---|---|---|
| A 47-row | plain_f2 | 17 | 17000 | 0 | 4 | 0 | 1 | PASS |
| A 47-row | plain_ctl_stock | 17 | 5100 | 0 | 4 | 0 | 0 | PASS |
| A 47-row | plain_ctl_rot | 17 | 5100 | 15 | 2 | 0 | 0 | FAIL |
| A 47-row | rz_f2 | 19 | 5700 | 0 | 3 | 0 | 0 | PASS |
| A 47-row | rz_ctl_stock | 19 | 1900 | 0 | 3 | 0 | 0 | PASS |
| A 47-row | rz_ctl_rot | 19 | 1900 | 17 | 2 | 0 | 1 | FAIL |
| A 47-row | ctx_f2 | 13 | 3900 | 0 | 1 | 0 | 0 | PASS |
| A 47-row | ctx_ctl_stock | 13 | 1300 | 0 | 1 | 0 | 0 | PASS |
| A 47-row | ctx_ctl_rot | 13 | 1300 | 13 | 0 | 0 | 0 | FAIL |
| A 47-row | imp_f2 | 27 | 8400 | 0 | 7 | 0 | 0 | PASS |
| A 47-row | imp_ctl_stock | 27 | 2800 | 0 | 7 | 0 | 0 | PASS |
| A 47-row | imp_ctl_rot | 27 | 2800 | 23 | 0 | 0 | 0 | FAIL |
| A 47-row | pinned fill a5a5a5a5, _PPStreamChunkGetStream 1000 trials | 1 | 1000 | 0 | 0 | 0 | 0 | PASS |
| A 47-row | pinned fill 3c3c3c3c, _PPStreamChunkGetStream 1000 trials | 1 | 1000 | 0 | 0 | 0 | 0 | PASS |
| B 107-ext | plain_f2 | 46 | 13800 | 0 | 7 | 0 | 0 | PASS |
| B 107-ext | plain_ctl_stock | 46 | 4600 | 0 | 11 | 0 | 0 | PASS |
| B 107-ext | plain_ctl_rot | 46 | 4600 | 29 | 0 | 0 | 0 | FAIL |
| B 107-ext | rz_f2 | 68 | 20400 | 1 | 6 | 0 | 0 | FAIL |
| B 107-ext | rz_ctl_stock | 68 | 6800 | 0 | 6 | 0 | 0 | PASS |
| B 107-ext | rz_ctl_rot | 68 | 6800 | 54 | 1 | 0 | 0 | FAIL |
| B 107-ext | ctx_f2 | 21 | 6300 | 0 | 5 | 0 | 0 | PASS |
| B 107-ext | ctx_ctl_stock | 21 | 2100 | 0 | 5 | 0 | 0 | PASS |
| B 107-ext | ctx_ctl_rot | 21 | 2100 | 19 | 0 | 0 | 0 | FAIL |
| B 107-ext | imp_f2 | 26 | 7800 | 0 | 5 | 0 | 0 | PASS |
| B 107-ext | imp_ctl_stock | 26 | 2600 | 0 | 5 | 0 | 0 | PASS |
| B 107-ext | imp_ctl_rot | 26 | 2600 | 23 | 1 | 0 | 0 | FAIL |

Discarded ND trials: ConstantAllocationList D4 (`__ZN22ConstantAllocationListD4Ev`) 1 of 1000 in chain A plain, 1 of 100 in chain A rz_ctl_rot (the stock disagrees with itself on that trial; the PASS does not cover it).

## The one DIFF: _PPParserScopeAddMacro (chain B rz, trial 118 mode 0) - PROVEN harness cause, no rebuilt defect

Stock 0x97b7ce10, unedited function (source identical in a42e8658 and 119bd566). Stock st=0 r3=5004ac24; rebuilt st=10 (SIGBUS) r3=0. Same DIFF on a42e8658, 108004e8, 119bd566 (it never ran in this set before, so it never passed there).

Machine code, all 13 stock instructions vs 14 rebuilt (52 vs 56 bytes): identical except (a) one extra `or r9,r3,r3` (from `return (int)scope`) and (b) r9 instead of r3 as base of `lwz r2,0xc / stw r0,8 / lwz r0,0xc / stw r4,0xc`; two branch targets shift by one word. The faulting `stw r4,0x1c(r2)` is the same in both.

Cause chain (every step measured, `~/rung3/g181/f13_b1/out9_psm`, `out11_psm`):
1. `FNFUZZ_ONE=R:118` and `S:118` under gdb-696 (no handlers): BOTH images fault at `stw r4,0x1c(r2)` with r2=0x97bdadef, r4=0x50048808: KERN_PROTECTION_FAILURE at 0x97bdae0b = inside the STOCK image's text (PPCRuntimeCompilerWriteDestinationNO+131). The arena word is the same for both images.
2. Forked path (`ONERUN`): stock st=0, rebuilt st=10. `guard_install` (default on) makes the text of the image it guards writable in that child: for the rebuilt image `mprotect(RWX)`; for the stock image, whose prebound text sits in dyld's shared region (`r-- max r--`, so mprotect fails, #328), the fallback `vm_protect(RW|VM_PROT_COPY)` (private copy-on-write). So in the stock child the stock text is writable and the wild store succeeds (corrupting stock code bytes in that child only); in the rebuilt child the stock text stays read-only.
3. `FNFUZZ_GUARD=0` (guard off): forked stock st=10 AND rebuilt st=10, digests equal (de90da4a); 300-trial row: 0 differ, PASS.
4. `FNFUZZ_MAPZERO=97bdae0b` (page at the target made writable in both): stock and rebuilt st=0, r3 5004ac24, digests equal (881a50e3).
5. Stock-copy ledger, same trial, forked: st=0 / st=0, digests equal. Pinned fills a5a5a5a5 and 3c3c3c3c (300 trials): trial 118 still differs identically (not stack-fill dependent).

Result: not a rebuilt defect; the two images behave identically on this input once the harness asymmetry (stock text made RWX only in the stock child) is removed. Row class: B, cause proven, dynamic evidence with GUARD=0 and MAPZERO. Harness note for F: the asymmetry can make any wild store into the stock image's text look like a stock/rebuilt difference.

