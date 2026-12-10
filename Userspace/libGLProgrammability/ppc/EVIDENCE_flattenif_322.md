# _FlattenIf r1+0xe0..0x188 — what the data really is (issue #322)

Method (static): stock `_FlattenIf @ 0x97c0b938` disassembled (`/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib`),
every `r1`-relative load/store and every `addi rX,r1,N` tabulated, callees read in the corpus (part_016/018/019).
Built images compared: fixed `e31bbd26` and pre-fix `86958be2` (G5 `~/rung3/us_<sha>/sbs`, `otool -tV`).

## Access widths in r1+0xe0..0x188 (stock)
Only `stw`/`lwz` (4 bytes) and `sth`/`lhz` (2 bytes). No byte, no `lfd/lfs/stfd` (the only `stfd` is at 0x1c8, a separate
8-byte zeroed local outside the range), no `lmw/stmw`, no strings, no pointers stored in the range. Every halfword access is at
word+2 (0xfe 0x106 0x11e 0x15e): the LOW half of a big-endian 32-bit slot (a 16-bit register number held in a word).
So the range is words, not bytes/doubles/arrays-of-bytes; `uint opFrame[42]` is the right element width, and
`CONCAT22(old high half, half)` for the u16 stores is the right way to write them.

## Per-range table (stock offsets; opFrame index = (off-0xe0)/4)
| range | opFrame | what | width | written by | read by |
|---|---|---|---|---|---|
| 0xe0..0x108 | [0..9] | 0x28-byte register info `{regNum(u16 in word), bank 0-7, precision, type, size, isConst, const[4] (4 floats, ints when type==1)}` | words | caller stw 0xe0/0xe4 (key = first 8 bytes); `_GetRegisterTypeInfo` fills [2..9] | `_HashTableGet` (key, hash+equals callbacks); `_AddTempRegister(stream,[2],[3],[4])` = lwz 0xe8/0xec/0xf0; `memcpy(.,.,0x28)` x4 (two malloc'd copies per miss) |
| 0xe0..0xeb | [0..2] | hash-set iterator `{set, bucket, entry}` (time-shared with the register info) | words | `_HashSetIteratorSetup` | `_HashSetIteratorNext` |
| 0xf0..0x127 | [4..17] | op record #2 (the "pair" op, 0x38 bytes, hdr 0x20000000) | words + u16 at +0xe, +0x16 | stw/sth in the pair loop | `_PPStreamInsertOperationAfterChunk` (memcpy 0x38) |
| 0x110..0x147 | [12..25] | op record #1 (cond op, hdr 0x40900000) | words + u16 at +0xe (0x11e), +0x16 | stw/sth | `_PPStreamInsertOperationBeforeChunk` (memcpy 0x38); lhz 0x11e/lwz 0x118 re-read |
| 0x130..0x13b | [20..22] | iterator (overlaps op#1 words 8..10; op#1 is dead by then) | words | Setup | Next |
| 0x150..0x187 | [28..41] | op record #3 (endif/free op, hdr 0x60f80000) | words + u16 at +0xe (0x15e) | stw/sth | InsertOperationAfterChunk (memcpy 0x38) |
| 0x150..0x15b | [28..30] | iterator (time-shared with op #3 header) | words | Setup | Next |

Op record (14 words): 0 header, 1 type/precision word, 2 dest word, 3 dest regnum (u16 low), 4..11 four source (word, regnum) pairs,
12 = copy of chunk+0x3c, 13 = operation-text length (opRecord+0x34; 0 here, so no text follows).
The objects are TIME-SHARED slots of one frame (key / iterators / op1 / op2 / op3 overlap by design); every op record is fully
written (all 14 words) before it is passed on, so no stale value from an overlapped slot is read.

## Is the corpus right?
Yes: `uint opFrame[42]` at +0xa0 from the stock base (built image: base r1+0x40; key 0x40, op2 0x50, op1 0x70, iter 0x90,
op3 0xb0, op1 aux 0xa0/0xa4 — every relative offset equals stock: delta 0xa0). No access is wrongly 4-byte; nothing changed in the corpus.
frame_ptrarg_audit on HEAD: 0 `_FlattenIf` hits; on the pre-fix source (86958be2): 9 hits.

## Why the unfixed build matched anyway
Pre-fix gcc 7 kept each 14-word op object contiguous (op1 0x130..0x168 in the built image), which is all the 0x38 memcpy needs.
The one cross-object distance the pre-fix source depended on (`condInfo0 + 0xe0` = op1 src0 word; stock 0x40 -> 0x120) also held
in the built image (condInfo0 r1+0x60, op1 src0 r1+0x140). Both are properties of gcc's slot ordering for that source — luck of the
compiler layout, not of the link step (link renaming only changes identifiers, the layout is the compiler's). Pre-fix key->op1
distance was 0xf8, stock 0x30, but no code depended on it. Hence: latent, no observable effect, fixed so it no longer depends on the compiler.

## Control for criterion 2
The unfixed *image* cannot be flagged (it is correct). Controls that exist: (a) the audit flags the pre-fix SOURCE (9 hits, 0 after);
(b) fork C's known-bad image c65584e0 (explicit split of op3 header) flags in RUNINIT 198/200 trials, the fixed image is clean.
Not re-run here: corpus unchanged, so the earlier trace_diff/fuzz of e31bbd26 stands.
