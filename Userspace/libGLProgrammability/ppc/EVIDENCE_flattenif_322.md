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

## Is the corpus right?
Yes: `uint opFrame[42]` at +0xa0 from the stock base (built image: base r1+0x40; key 0x40, op2 0x50, op1 0x70, iter 0x90,
op3 0xb0, op1 aux 0xa0/0xa4 — every relative offset equals stock: delta 0xa0). No access is wrongly 4-byte; nothing changed in the corpus.
frame_ptrarg_audit on HEAD: 0 `_FlattenIf` hits; on the pre-fix source (86958be2): 9 hits.

## Why the unfixed build matched anyway: the LINK STEP, not gcc luck
`Tools/userspace/link_config/glprog.json` has `mirror_frames: true`; `link_corpus.py` (line ~1540) runs `rewrites.mirror_frame` on every function not in `mirror_skip`, which
puts every Ghidra-named stack local (`local_NN`) into ONE `ghidra_frame[N]` array at its stock offset (docstring: "gcc -O0 lays separate scalars out in any order ... the frame
array reproduces the stock layout exactly"). The linked tree of the unfixed image (`~/rung3/us_86958be2/glprog/part_019.c`, `_FlattenIf`) has `unsigned long long ghidra_frame[70]`
with op1/op2/op3/pair slots as `local_1e0..local_100` (172 ghidra_frame references). In the built image they sit at stock-relative offsets (stock + 0x20: op2 hdr 0x130 vs stock 0x110,
op3 hdr 0x170 vs 0x150, condInfo0 0x60 vs 0x40), so `&op2Header` was contiguous and `condInfo0 + 0xe0` hit op2's src0. The one object NOT mirrored was `keyInfo[10]` (renamed, a plain
local at r1+0x38; stock 0xe0): its overlay with the pair-op words was not reproduced, and nothing depended on it. So the SOURCE hazard (#322) was real but masked in the image by mirror_frame.

## Control for criterion 2 (re-evaluated)
Control on unfixed SOURCE without the masking: link 86958be2 with `mirror_skip=["_FlattenIf"]` (glprog_skip.json), build, fnfuzz graph spec + RUNINIT, 200 trials vs stock:
**198 differ (FAIL)**. Layout in that image: op2 hdr r1+0x1d4, op3 hdr r1+0x144 (stock: op3 0x40 ABOVE op2; here 0x90 BELOW) - gcc scatters the locals. So the unfixed source is
only correct because the link step mirrors the frame. That is a legitimate control (unfixed source, no mirror => fails).
Caveat, not established: the FIXED source with the same `mirror_skip` also FAILS (200/200). So with mirroring off the rest of the function's scalar locals
(condInfos/srcInfoPtrs/... still `ghidra_frame` slots) also need the mirror; this control shows the function depends on mirror_frame, it does NOT show that the opFrame object alone
makes the function independent of it. Whether the op objects alone are now safe without the mirror is not separated (would need the other locals fixed too).
Also: audit flags the pre-fix SOURCE (9 hits, 0 after); known-bad image c65584e0 (op3 header split) flags 198/200 in RUNINIT; fixed image e31bbd26 PASS (200 trials, RUNINIT).
