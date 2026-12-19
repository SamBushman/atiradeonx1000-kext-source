# fragmentInstructionToIL (GLDriver stock 0x46e90, head f358 0x4ab60) — fork F, Dec 19
True extent 0x46e90..0x48da0 (7952 B), 330 callsplit leaders (LEADERS_true_extent.tsv col 5). SELECTED.txt = greedy covering set of specs (fr_fi_*.spec), emulator-PREDICTED union 279/330; UNHIT_emulator.txt = leaders no candidate reached. Emulator results are predictions only; real-run coverage is the claim.
Spec: arg0 = translator (0x38 B, fpilCreateTranslator layout; token buffer +0x28 pre-sized FITOK 0x200 B, cap +0x30) with program record array (count +0x50, offset +0x54 in 8-B units). Observable: add `gwatchp` on the translator token buffer/count/status (+0x28/+0x2c/+0x24). gen_fi.py rand SEED N DIR regenerates candidates.

## Update (coordinator order, Dec 19 late)
- SELECTED.txt now 3 candidate pools (seeds 4/5/6, seed 5 = opcode-0x22 array-source mode, seed 6 adds opcodes 0x68..0x70, constant-register entry at program+0x180, count-0 and class-0 specs): emulator-PREDICTED union 318/330. Still unhit in the emulator (UNHIT_emulator.txt, 12): 46f24 (needs fragmentOpcodeInfoFlagMask_001db344 nonzero in bit 3 -> forced-arm via gset only), 46fa8, 470f0, 47228, 47234, 48098, 480ac, 48124, 4818c, 482b4, 4868c, 48908. Real runs decide.
- Siblings: fpilTranslateSource (fi02, stock 3f1c0, 29 leaders) and fpilTranslateSourceWithSwizzle (fi03, 3f4e0, 5 leaders) specs fr_fpilsrc_*.spec / fr_fpilsw_*.spec (19), emulator 29/29 and 5/5. Ledgers fi_sib_ledger_{f358,sc,rot}.tsv (heads 43470 / 437c0 from nm of the f358 image; rot swaps them), rows fisib_cmds_*.tsv, blocks_gld_fisib.tsv.
- Observability: gwatchp @TR chain on token buffer (+0x28), words +0x20/+0x24/+0x2c, as before.

## fi01 rot partner (Dec 19, H's request)
fi_gld_ledger_rot.tsv: fi01 now swaps in `fpilEmitEmptyProgram` (stock 0x3f850, f358 head 0x43b00; same `(translator)` -> int signature, resets +0x24/+0x2c and writes tokens into the +0x28 buffer, so its token/count/status watches differ from fragmentInstructionToIL's) instead of 0xd3cd0 (which only faulted). Expected: rot DT on every spec that emits tokens; a spec whose program produces exactly fpilEmitEmptyProgram's output would be indistinguishable (unlikely).

## Dec 19 later: 5 more specs for the leaders only fr_fi_r6_209 (#371) reached
Seeds 7-9 (400 candidates each): emulator-predicted hits of 47228/47234 (r7_135), 481b4/481c4 (r7_145), 48458 (r7_228), 4868c (r8_89), 48a68/48b20/48b40/48b48 (r7_250) — all 10 now reached without r6_209. Rows appended to fi_cmds_{f358,rot,sc}.tsv; SELECTED.txt extended. Still unreached in the emulator (9): 46f24 46fa8 470f0 48098 480ac 48124 4818c 482b4 48908 (46f24 needs fragmentOpcodeInfoFlagMask_001db344 bit3 nonzero: gset/forced-arm only; others to analyse). Predictions only; real runs decide.

## Hand-built probes (Dec 19)
- fr_fi_x5_0: opcode 0x43 (class 2), src1 word bits5..7=5 -> 470f0 (emulator-predicted).
- fr_fi_k3_0: opcode 0x6c, dst +6 index 0x30 -> record word 0x180 (0xc010000, >>26&7=3) -> _fpil classifier 0x3ed50 returns 1 -> 48098.
- fr_fi_k4_0: same with index 0x38 and `set 0x1c0 0x10000000` (>>26&7=4) -> returns 2 -> 480ac and 48124.
Remaining unreached (6): 46f24 (flag-mask bit3: forced arm), 46fa8 (needs opcode 0x47 which has opcode class 0 so the class-2 gate at 46f44 excludes it: dead on stock), 4818c and 482b4 (`bne` after _fpilReserveTokens 0x3fbf0 returns nonzero = allocation failure arm), 48908 (nop pad, fallthrough only if r25!=0x4d at the dispatch tail, not reachable for the table's opcodes). 4818c/482b4 need a failing realloc (token cap 0x30 field small + allocator failure) = forced-arm/solver job.

## Forced-arm specs for the 5 leftover leaders (Dec 19, H's coordinator rule)
Each spec header states the patch/fault. Rows appended to fi_cmds_{f358,rot,sc}.tsv; patched rows carry `FNFUZZ_DATA=fi_gld_f358.data` (stock/f358 addresses; rot uses it too) or `fi_gld_sc.data` (sc: both columns stock). The patch is applied identically to BOTH images by `gset`.
- f46f24: gset FIFLAG=1 (fragmentOpcodeInfoFlagMask 0x1db344 / head 0x1e9e34, normally 8) + opcode 0x24 (table flags 1): (flags & mask) != 0 -> 46f24 skip arm.
- f46fa8: gset FIOP47=0x40000 (opcode 0x47 table word0, class 0 -> 2; stock 0x1db0a4 / head 0x1e9b94) -> passes class gate, reaches 46fa8.
- f48908: gset FIOP7E=0xe0000 (unused opcode 0x7e word0, class 0 -> 7; stock 0x1db414 / head 0x1e9f04) -> class-7 chain falls through to 48908.
- f4818c: NO patch; token cap (+0x30)=4 with real buffer, opcode 0x6c (dst index 0x38, word 0x1c0=0x10000000 -> classifier 2) -> reserve must grow; realloc import returns 0 in imp rows. Emulator predicts 4818c (caps 1..6).
- f482b4: NO patch; token ptr NULL, cap 0, opcode 0x0a with 1 temp src -> malloc returns 0 -> 482b4. Emulator predicts 482b4.
Head table address of word0 = 2004772(0x1e9b94-based) computed from head_gld dsyms (fragmentOpcodeInfoTable_001dac34 = 0x1e9b24+...; see fi_gld_f358.data). Needed still per rule: a same-copy control (sc rows, 0 differ) and rot control (rot rows) — all three row sets are queued. Emulator cannot model gset, so 46f24/46fa8/48908 are real-run only; if a patched run does not hit the leader, report which guard differs.
