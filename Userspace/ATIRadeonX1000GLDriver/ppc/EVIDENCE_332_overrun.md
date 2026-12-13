# #332 / #64 "crash #3": is the `case 0x28: extraOutputWords += 110` (ilRewriteForTextureState sizing pass) a root-cause fix?  (fork H, Dec 12)

Answer: no. It is a rebuilt-only addition that is not needed and double-counts a budget the stock sizing tail already has. The commit removes it.
What is NOT established: the original Sept 28 crash #3 cause (the live repro state no longer exists; see "Not established").

## 1. Static: ilEmitShadowStateTokens (rebuilt part_018.c:193) vs stock 0xc7930 (2004 bytes), block by block
Stock disassembly: ~/g5logs/dec12_f/nargs/gld_ATIRadeonX1000GLDriver.dis (extract: ~/g5logs/dec12_f/ilemit_stock.dis). Words emitted per block, stock == rebuilt:
- 0x22fc!=0: per active slot (0x21f0+4i != 0) 4 words (stock 0xc796c..0xc79ac, addi r3,r3,0x10), then case 0x22fc==1: 9 words (0xc7aa8 addi 0x24), ==2: 12 (0xc7bac addi 0x30), ==3: 16 (0xc7ce0 addi 0x40), then per slot 7 words (0xc7da0 addi 0x1c).
- 0x21d0!=0: 6 words per active slot (0xc7e64 addi 0x18). Third loop: 3 words per active slot (0xc7ec4 addi 0xc).
- 0x220c&&0x2204&&0x2234==0: 5 words (0xc7fdc addi 0x14). (0x2218||0x2220||0x2234==0): 3 words if 0x2214==0&&0x221c!=0 (0xc8064), then if 0x2234==0: 3 words, +3 if 0x2310 (0xc80f4).
- Return value: the current write cursor in all paths (stock r3 at 0xc80fc); the rebuilt returnedCursor is assigned on every path (fix a3d2fab0). No transcription difference found in counts, conditions or return value.

## 2. Static: opcode 0x28 in the stock sizing pass
Stock sizing dispatch table 0xcb240 (r31 0xcaea8 + 0x398), entry 0x28 (0xcb2e0) = 0x7b8 -> 0xcb9f8 `addi r7,r7,4` (one word), identical to entries 0x27,0x29,0x2a,0x2b. Stock write pass table 0xcbc4c, entry 0x28 -> 0xcc844: `bl 0xc7930; stw r29,0(r3); addi r3,r3,4`. So stock sizes 0x28 as one word and writes ilEmit's output + the token, exactly like the rebuilt before the +110.
Stock does budget ilEmit's output, but from STATE, in the sizing tail (rebuilt part_018.c ~2992-3046; stock 0xcba1c..0xcbbcc), from the same ilUsageState words ilEmit reads (frame offset - 0x1a4 = ilState offset; in the link tree the locals overlay at their Ghidra frame offsets: featureSelector local_9d90 = ilState+0x22fc, oneWord local_9e58 = +0x2234, neverSetFlagA/B/C/D/E/F/I = +0x2204/0x220c/0x2214/0x2218/0x221c/0x2220/0x2310, perOutputFlags local_9e9c = +0x21f0, isFragmentProgram = +0x21d0; ilUsageState local_c08c).
Every IL producer appends exactly one 0x28 (part_016.c:6193/9006/9313, part_006.c:916/7911), so ilEmit runs once per stream.

## 3. Static proof over all states: budget_model.py (evidence_332_overrun/)
Enumerates fs in 0..4, 4 slot flags, isFragmentProgram, A, B, oneWord==0, D, F, C, E, I (40960 states): emission words of ilEmit vs the sizing-tail words. Result: emission <= budget in all 40960 states (max(emit-budget) = 0), also with the prologue's +0x14 left out and before using the malloc's +0x10 slack. So no state makes ilEmit exceed what the stock formula budgets; the +110 is not needed for ilEmit.

## 4. Dynamic: rebuilt image with the bonus removed, 86-program GL suite, overrun detector
Image: ~/rung3/h_ov/gld_link (F's trial tree gld_trial332 with `+ 0` instead of `+ 110`, plus detector: records malloc size, compares the write cursor against the allocation at every token and logs used/size at the end of the write pass; patch scripts patch_ov*.py). Run: Tests/run_gl_feature_suite.sh via gld_redirect (only GLDriver redirected), ~/rung3/h_ov/suite_diag (86 programs, suite_diag_summary.tsv).
- 490 ilRewriteForTextureState compiles; H_OVER lines: 0; margin = size - used: 487 compiles 16 (= the +0x10), 3 compiles 12.
- The 3 compiles (gl_feature_polymode_linestipple/smoothing/stipple, call #6, 8-token stream 1,0x10200,0x01ff0016,0x120000,0x47,0x170000,0x120000,0x28) use one word more than the counted words (inside the 0x10 slack). Source of that word not identified, and not compared against stock (no stock instrumentation run); ilEmit is excluded by section 3. Not an overrun.
- Suite result: all programs exit 0 except gl_feature_renderer_switch_test rc=127 (CFMessagePort bootstrap_register failure for the process; environmental, not a GLDriver output).
Control for the detector: it compares writeCursorNext to base+size at every token; positive control not run (no overrun available). The H_END used/size pairs show it measures the real sizes.

## 5. Not established
- The cause of the Sept 28 live crash #3 (watchpoint saw constRecordPtr == the corrupted freed block, tokenWord 0x28). Facts: a3d2fab0 (uninitialised ilEmit return, 15:31) and the +110 (52e77e1f, 15:58) are 27 minutes apart; the a3d2fab0 message says that fix was not the direct trigger of that corruption. Fixes since (many dropped-argument/frame/flag fixes in this issue and #70) changed the states ilRecord*/ilMark* write. The original repro (older image) cannot be re-run. Suggested follow-up if wanted: stock-vs-rebuilt gdb capture of (malloc size, final cursor) on the same program.
- Whether stock itself can overrun: static section 3 says no for ilEmit; the 1-word excess of section 4 is unexplained.

## 6. Change in this commit
part_018.c: removed `case 0x28: extraOutputWords += 110` and merged 0x28 back into the single-word group (as in stock). Not yet built as a main-head image; verification above is on F's trial tree (same code except the removal). Unpushed.

## 7. Follow-up gates (Dec 12 23:20; all in evidence_332_overrun/)
- The 1-word excess of the three stipple compiles: ilEmitPrologue emits the 0x21d0 block twice (3+3 words) against the sizing tail's +0x14 (5 words); stock 0xc8110 has the same two blocks (0xc8248, 0xc8574) and the same budget. budget_model2.py (ilEmit + ilEmitPrologue, 81920 states): max(emission - budget) = 1 word <= the malloc's 4-word slack. Per-token write ring: patch_ov4.py.
- Positive controls for the detector (images built from the diagnostic tree): per-slot sizing terms zeroed -> H_OVER in 3 programs (used 0x5c, size 0x44); sizing reduced by 0x14 -> H_OVER in 74 programs.
- Image from the commit (gld_h23e0, build.rc 0, md5 ec5a20983296e58b763b7bdfd4d4ca0f) vs an image of unmodified main (gld_hbase): imgdiff_h23e0_vs_hbase.tsv = ilRewriteForTextureState SEMANTIC + arbProgramIrToText/gld_buildHardwareStateBuffer MOVES (uniform +0x20 address shift). 86-program suite on the new image: 0 fail-lines.
- fnfuzz_F13 imp rows gld_compileILProgram/ilRewriteForTextureState (run_fz.log, ledgers led_*.tsv): new image / baseline / stock-copy 0 differ, mismatch control 2 differ; the baseline also passes, so these rows do not exercise the removed bonus.
- Crash #3 cause: not established (commit history in the #332 comment: 7461e51a, a3d2fab0, 52e77e1f, 7e96bffa).

## Addendum: the MOVES rows of imgdiff_h23e0_vs_hbase.tsv, literally (2026-12-13)
Same method as `EVIDENCE_334_dso.md` (criterion 4 section): `global_shift.py` / `movesdiff2.py`, output `evidence_332_overrun/shift_h23e0_vs_hbase.txt`. The only changed function is `ilRewriteForTextureState` (2392 -> 2384 insns, -0x20); the text is right-aligned in `__TEXT`, so `__text` starts at 0x1320 instead of 0x1300 (+0x20) and the code before it moves +0x20, after it -0x20. Whole image except `ilRewriteForTextureState`: 464606 lines, 24592 differing, **24592 explained by the constant shift (0, +0x20, -0x20), 0 unexplained**; `arbProgramIrToText` 1117 differing, all +0x20; `gld_buildHardwareStateBuffer` 7 differing = 5 shifted operands + 2 `lis` hi16 carries (`lis r2,2 -> 3`). The classifier shows only these two because after masking exactly one line (`addi r2,r2,0xfc -> 0x11c`) resp. the two `lis` lines still differ.
