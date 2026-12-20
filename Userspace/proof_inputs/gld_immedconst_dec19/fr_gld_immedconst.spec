# ImmedConstBuffer__vslot{15,35,83,167,171,175,179,183,191,235,283} directed spec (fork F, Dec 19). All 11 rows are the same 84-byte wrapper (decoded from the stock GLDriver): r6 = the driver context, r25 = ctx[0x374] = a bump allocator {+8 cursor, +0x10 limit, +0x14 last}; it calls _gldBumpAlloc 193e18(alloc, 0x34/0x38/0x44) (grows through 193d98 when cursor+size > limit), stores the allocator at obj[0], and calls a per-slot constructor (obj+4, r3, r4, r5, ctx), returning obj+4. The constructors only store (they call the base constructor 12379c, which makes four more small bump allocations and stores ctx counters at +0x334..0x348), except vslot83/191 which read ctx[0x6c4]+0x30 flags (0 skips the allocation branches). So: ALLOC is one 0x2000-byte node with cursor/limit pointing inside itself (self 0x8 0x100 / self 0x10 0x1f00), the ctx has +0x374 -> ALLOC and +0x6c4 -> a zero 0x400 node (flags 0); r3/r4/r5 are random words (stored only). Every completing trial hits all 3 blocks of each wrapper. Run: FNFUZZ_GRAPHSPEC=<spec> FNFUZZ_PROFILE=graph, FNFUZZ_LISTCTX unset, rz mode, ret type i (the returned obj+4 is an arena pointer, same in both images).
type ICALLOC 0x2000
  self 0x8 0x100
  self 0x10 0x1f00
type ICSUB 0x400
type ICCTX 0x1000
  ptr 0x374 ICALLOC
  ptr 0x6c4 ICSUB

func ImmedConstBuffer__vslot283
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot235
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot15
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot83
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot35
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot167
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot171
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot183
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot179
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot175
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
func ImmedConstBuffer__vslot191
  arg 0 rand
  arg 1 rand
  arg 2 rand
  arg 3 ptr ICCTX
