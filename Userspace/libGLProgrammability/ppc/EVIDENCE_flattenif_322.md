# _FlattenIf r1+0xe0..0x188 — what the data really is (issue #322)

Method (static): stock `_FlattenIf @ 0x97c0b938` disassembled (`/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib`),
every `r1`-relative load/store and every `addi rX,r1,N` tabulated, callees read in the corpus (part_016/018/019).
Built images compared: fixed `e31bbd26` and pre-fix `86958be2` (G5 `~/rung3/us_<sha>/sbs`, `otool -tV`).

## Access widths in r1+0xe0..0x188 (stock)
Only `stw`/`lwz` (4 bytes) and `sth`/`lhz` (2 bytes). Access width does NOT exclude pointers (a 32-bit pointer is a `stw`/`lwz`): the iterator word 0 is one (see below). No byte, no `lfd/lfs/stfd` (the only `stfd` is at 0x1c8, a separate
8-byte zeroed local outside the range), no `lmw/stmw`, no strings. The only pointer in the range is word 0 of each of the three hash-set iterators. Every halfword access is at
word+2 (0xfe 0x106 0x11e 0x15e): the LOW half of a big-endian 32-bit slot (a 16-bit register number held in a word).
So the range is words, not bytes/doubles/arrays-of-bytes; `uint opFrame[42]` is the right element width, and
`CONCAT22(old high half, half)` for the u16 stores is the right way to write them.

## Per-range table (stock offsets; opFrame index = (off-0xe0)/4)
| range | opFrame | what | width | written by | read by |
|---|---|---|---|---|---|
| 0xe0..0x108 | [0..9] | 0x28-byte register info `{regNum(u16 in word), bank 0-7, precision, type, size, isConst, const[4] (4 floats, ints when type==1)}` | words | caller stw 0xe0/0xe4 (key = first 8 bytes); `_GetRegisterTypeInfo` fills [2..9] | `_HashTableGet` (key, hash+equals callbacks); `_AddTempRegister(stream,[2],[3],[4])` = lwz 0xe8/0xec/0xf0; `memcpy(.,.,0x28)` x4 (two malloc'd copies per miss) |
| 0xe0..0xeb | [0..2] | hash-set iterator, time-shared with the register info (per-word types below) | `{HashSet *set (POINTER), uint bucketIndex, uint entryIndex}` | `_HashSetIteratorSetup` (stw r3->+0, 0->+8, 0->+4: writes all 3) | `_HashSetIteratorNext` (lwz +0 = set; set+0 = bucket count, set+4 = bucket array of 8-byte {count, entries*}; +4 bucket idx; +8 entry idx; returns the entry pointer) |
| 0xa0..0xd7 | op1[0..13] | op record of the compare loop (two iterations; hdr `(opcode&0xff)<<18 | 0x20000000`; inserted before ifChunk at stock 0x97c0baec with r4=r1+0xa0) | words + u16 at +0xe (0xae), +0x16 (0xb6) | stw/sth, zeroed at 0xa0..0xd4 | `_PPStreamInsertOperationBeforeChunk`; lwz 0xa4/0xa8/0xb0 read back after the insert |
| 0xf0..0x127 | [4..17] | op record #2 (the "pair" op, 0x38 bytes, hdr 0x20000000) | words + u16 at +0xe, +0x16 | stw/sth in the pair loop | `_PPStreamInsertOperationAfterChunk` (memcpy 0x38) |
| 0x110..0x147 | [12..25] | op record #1 (cond op, hdr 0x40900000) | words + u16 at +0xe (0x11e), +0x16 | stw/sth | `_PPStreamInsertOperationBeforeChunk` (memcpy 0x38); lhz 0x11e/lwz 0x118 re-read |
| 0x130..0x13b | [20..22] | iterator {set*, bucket, entry} (overlaps op#1 words 8..10; op#1 is dead by then) | words | Setup | Next |
| 0x150..0x187 | [28..41] | op record #3 (endif/free op, hdr 0x60f80000) | words + u16 at +0xe (0x15e) | stw/sth | InsertOperationAfterChunk (memcpy 0x38) |
| 0x150..0x15b | [28..30] | iterator {set*, bucket, entry} (time-shared with op #3 words 0..2) | words | Setup | Next |

Op record (14 words): 0 header, 1 type/precision word, 2 dest word, 3 dest regnum (u16 low), 4..11 four source (word, regnum) pairs,
12 = copy of chunk+0x3c, 13 = operation-text length (opRecord+0x34; 0 here, so no text follows).
The objects are TIME-SHARED slots of one frame (key / iterators / op1 / op2 / op3 overlap by design); every op record is fully
written (all 14 words) before it is passed on, so no stale value from an overlapped slot is read.

## Iterator words and every time-sharing overlap (stock + corpus)
Iterator = `{HashSet *set; uint bucketIndex; uint entryIndex}` (Setup/Next disassembly above; corpus `_HashSetIteratorSetup`: `*it=set; it[1]=0; it[2]=0`).
A pointer is a uint on this 32-bit target, so `uint opFrame[]` holds it correctly; a union/struct would only document it (not changed: no codegen effect, would force a full re-verify).
Per overlap, "later object writes every word before reading it":
- key/regInfo [0..1] over iterator A [0..1] (pointer, bucket): stock writes `stw 0xe0`/`0xe4` before every `_HashTableGet`; corpus lines 180-181/207-208 likewise. OK.
- regInfo [2..4] (read as `_AddTempRegister` precision/type/size, lwz 0xe8/0xec/0xf0) are written only by `_GetRegisterTypeInfo`; its case 0 skips them when the chunk is NULL, so they can be stale (iterator entry index / old op words, never the pointer). Identical in stock and corpus (same slots) - a stock behaviour reproduced, not a rebuilt defect.
- op2 [4..17] over regInfo [4..9]: all 14 words written in the pair loop (corpus 316-352) before `InsertOperationAfterChunk`; iterator A is [0..2], no overlap with op2.
- op1 [12..25] over iterator B [20..22] (op1 words 8..10): iterator B is Setup-ed (all 3 words) in the free loop after op1 is inserted/dead; op1 is fully rewritten (all 14 words, incl. zeroing [15..25]) before every Insert; CONCAT22 half-stores read a just-zeroed high half.
- op3 [28..41] over iterator C [28..30]: nested iterator C loop runs, then op3 [28],[29],[30],[31],[32..39],[40],[41] are all written (corpus 412-448) before the Insert; iterator B [20..22] does not overlap op3.
Dynamic proof: fixed image e31bbd26, RUNINIT (stack pre-filled 0x5a5a5a5a), kill spec, 200 trials vs stock: 0 differ, PASS (an uninitialised read of any overlapped word would differ).

## Is the corpus right? (corrected)
`uint opFrame[42]` element width and indexing are right. One error found in e31bbd26: it put the compare-loop op (stock r1+0xa0, 14 words, the op passed at the first
InsertOperationBeforeChunk, r4=r30=r1+0xa0) into opFrame[12..25] (r1+0x110, the branch op's slot) and claimed op1/op2 were "the same storage in the stock". The stock has them as
two separate 0x38 objects (0xa0 and 0x110). Behaviourally identical (fuzz clean) but not the stock layout; fixed in this commit (`fr.op1`).

## Mirror independence (this commit)
The whole stock frame r1+0x40..0x230 is now ONE struct `fr` (members at stock offset-0x40; typed: condInfo blocks, op1[14], opFrame[42], the three srcInfoPtr slots, flag tables, condInfos[2] pointers,
condOpcodes (the stfd local, 8 bytes {0,10}), branchTables[10], anl* words/pointers, selectScratch[3], loop-end pointer). Member names carry a `Slot` suffix because the link step's
local-rename rewrite (`unrename_locals`, rows in names_*.tsv) rewrites any identifier equal to a naming-row name, and mirror_frame then mangled the declarations (observed: `undefined1 ((unsigned char *)((char *)ghidra_frame + 0)) [8]`).
No Ghidra-named local is left, so `mirror_frame` has nothing to mirror: the linked `_FlattenIf` (and the whole linked glprog tree) is byte-identical with and without
`mirror_skip=["_FlattenIf"]` (`diff -q` of the two trees), and has no `ghidra_frame`. Built image (gcc 7, G5): the struct lands at r1+0x40: op hdrs at r1+0x110 / 0x150, addi r1 targets
0x40 0x48 0x70 0xa0 0xe0 0xf0 0x110 0x130 0x150 0x1c0 0x1c8 0x1d0... = the stock offsets exactly.
Why the old no-mirror fixed-source build failed 200/200: the other scalars (srcInfoPtrs 0x190..0x198 indexed as an array, anlSrc{Bank,Number,Negate}0/1 pairs read through pointers, condInfo0+Rest, flag tables, condInfos/condOpcodes/branchTables)
were separate locals and relied on mirror_frame for adjacency.

## Why the unfixed build matched anyway: the LINK STEP, not gcc luck
`glprog.json` has `mirror_frames: true`; `link_corpus.py` (~line 1540) runs `rewrites.mirror_frame` on every function not in `mirror_skip`, putting every Ghidra-named local into ONE
`ghidra_frame[N]` at its stock offset. The unfixed linked tree (`~/rung3/us_86958be2/glprog/part_019.c`) has `ghidra_frame[70]` (172 references); the built image has the objects at stock+0x20.
The one non-mirrored object was `keyInfo[10]` (nothing depended on it). So the source hazard was real but masked by the link step.

## Controls and results (all 200 trials, RUNINIT = stack pre-filled 0x5a5a5a5a, FNFUZZ_ARENA_KB=512, graph spec, G5 load < 6, one parent)
| build | result |
|---|---|
| unfixed source 86958be2, normal link (mirrored) | correct (earlier clean runs) |
| unfixed source 86958be2, `mirror_skip=[_FlattenIf]` (control) | **198/200 differ, FAIL** (op3 hdr r1+0x144, op2 hdr r1+0x1d4: gcc scatters the locals) |
| e31bbd26 (partial fix), `mirror_skip` | 200/200 differ, FAIL (the other scalars still needed the mirror) |
| this commit, normal link = `mirror_skip` link (identical trees) | **PASS 0 differ**, kill spec (`glp_flattenif_kill_spec.txt`) and plain spec (`glp_flattenif_spec.txt`) |
| known-bad c65584e0 (op3 header split), kill spec AND plain spec | **PASS, 0 differ, 0 UNINIT rows** (an earlier claim here that it flags 198/200 was fork C's and I could NOT reproduce it; withdrawn) |
trace_diff stock vs this image (`TD_ENTRYARGS=1 TD_HEAP=1 TD_REPAIR=12`, --all 16 --fuzz 150): 1931 runs, FAULT_MISMATCH 0, EFFECTS 0, READ_SET 0, UNINIT_REBUILT 0, 14 IDENTICAL / 320 REORDERED
(same writes/reads per segment, order differs); every run ends FAULT/FAULT in both images, so this row is weak on depth (stock coverage 344 insns, rebuilt 363) - the fnfuzz row above is the strong evidence.
frame_ptrarg_audit: source corpus 0 `_FlattenIf` hits (150 total elsewhere, #323), linked glprog tree 0 hits; pre-fix source 9 hits.
Not done: the other six rebuilt libraries were not rebuilt/re-run (only part_019.c changed).

## Literal check of criterion 2 (RUNINIT env FNFUZZ_STACKFILL=0 FNFUZZ_RUNINIT=1 FNFUZZ_STACKFILL2=5a5a5a5a, 200 trials, via us_<sha>/sbs, `fik_run.sh`)
Count of rows containing `REBUILT READS UNINITIALISED STACK` / count of `DIFF` rows (outputs `ri_<tag>.full` in ~/rung3/fnf_C, copies of the counts in ~/g5logs/dec10_322/ri_*.cnt):
| image | UNINIT rows | DIFF rows | RESULT |
|---|---|---|---|
| fixed 29519fa6 (us_ind322) | 0 | 0 | PASS |
| control: unfixed 86958be2 + mirror_skip (us_ctl322) | **0** | 1 (198/200 trials differ: stock st=0 r3=03800000, rebuilt st=10 r3=0) | FAIL |
| c65584e0 (kill spec; plain spec also 0/0) | 0 | 0 | PASS |
So the criterion's wording ("no ... UNINITIALISED STACK row, with a control on the unfixed image that does") is only HALF met by data: the fixed image has no such row, but NO control ever
produced the UNINIT row. The unfixed-source control is caught as a stock-vs-rebuilt DIFF (the rebuilt returns status 10, the same for either fill word, so the detector - which fires only when the
rebuilt result CHANGES with the fill word, fnfuzz.c ~line 1000 - does not). Not relabelled: it is a DIFF control, not an UNINIT control.

## difftest
`Tools/difftest/difftest.py` tests single functions of the stock vs rebuilt KEXT (unlinked MH_OBJECT kext images, Unicorn); it has no glprog/dylib mode, so it cannot be run on the changed glprog image.
The kext was not changed. The userspace equivalents above (fnfuzz differential, trace_diff, frame_ptrarg_audit) are what was run.

## Image for 29519fa6 (normal link; linked tree `diff -rq` identical to the one built; the evidence-only commits after it change no source)
- side-by-side form (`us_ind322/sbs/libGLProgrammability.dylib`, used by the fuzz): md5 fcfe4ee75355aa4a0bdabed1ef661b75, G5 ~/rung3/us_ind322/sbs/
- stock-install-name form (`us_ind322/glprog/libGLProgrammability.dylib`, for the gl2 install set): md5 936d37186b5d65b3ba68533b644f112a, G5 ~/rung3/us_ind322/glprog/
Built from the linked tree of HEAD 29519fa6 for part_019.c; the other glprog parts are as of that HEAD. Nothing installed.

## Criterion 2 control that yields the UNINIT row (byte-patched STOCK copy, `Tools/userspace/stockcopy_uninit_control.sh`)
Method (as gld_stockcopy_bad): copy the stock libGLProgrammability, change the displacement of ONE r1-relative load in `_FlattenIf` to a frame slot the function never writes
(pad words 0xd8/0xdc/0xde, never accessed in the stock), run it as the "rebuilt" image against the real stock: kill spec, 200 trials, `FNFUZZ_STACKFILL=0 FNFUZZ_RUNINIT=1 FNFUZZ_STACKFILL2=5a5a5a5a`.
FIRST ATTEMPT WAS INVALID: with the stock's own install name `dlopen` returns the stock image for the copy (a function replaced by `li r3,0; blr` still PASSed), so the first A-G
runs compared stock with itself; the copy needs a different install name (same length: `libGLProgrammabilitX.dylib`); after that the `li r3,0; blr` sanity patch gives DIFF 20/20.
| patched load (stock addr, orig -> new) | UNINIT rows | result |
|---|---|---|
| none (self control; re-patch of 0xe8 -> 0xe8) | 0 | PASS |
| B `lwz r2,0x118(r1)` @97c0c060 -> 0xd8 (op word, bits go into chunk+0x1c) | **1 row, 200/200 trials**: `REBUILT READS UNINITIALISED STACK (result changes with the stack fill word): st 0/0 r3 03800000/03800000 dg f595ba8f/2014bc07` | FAIL |
| C `lhz r2,0x11e(r1)` @97c0c088 -> 0xde (dest regnum half, stored to chunk+0x22) | **1 row, 200/200 trials**: `... dg 40cb66cc/42e05823` | FAIL |
| A `lwz r4,0xe8` @97c0bd1c -> 0xd8; D `lwz r5,0xec` @97c0bd20 -> 0xdc (AddTempRegister args) | 0 | PASS (value not output-relevant on the paths the spec reaches / not reached) |
| E/F/G `lwz` @97c0ba00/ba08/ba18 (first-loop op words) | 0 | PASS (masked/ not output-relevant) |
Fixed image 29519fa6 under the identical env/spec (`fik_run.sh ind322 200 1`): 0 UNINIT rows, 0 DIFF rows, PASS. So criterion 2 now has a control that yields the literal row (B, C) and the fixed image has none.
Partial-mirror control (unfixed source, mirror on, op3 header split = c65584e0): 0 UNINIT, 0 DIFF, PASS with both specs - in that build the extra local happened to sit next to written words; not informative.
