# gld_vreg_v1.spec (fork G, Dec 18): VRegInfo__ctor_12379c run with the REAL Arena__alloc (VERIFIED-DIFFERENTIAL) in both images; 0x12379c reads args this,r4,r5,r6 stored, r7=ctx (+0x348 counter, +0x374 arena)
# gld_loop_v1.spec (fork G, Dec 18): Block-derived objects of the GLDriver shader compiler (LoopHeader/LoopFooter/LoopRegister/...), layouts read from the stock disassembly (otool -tV, md5 5d63b5e3).
# Arena (0x193e18 bump allocator): +8 = current pointer, +0x10 = limit, returns +8 and advances it.
type Buf 0x8000
type Arena 0x40
  ptr 0x08 Buf
  set 0x10 0xfffffff0
# Context: +0x374 = arena, +0x32c = a counter incremented by the Block copy constructor 0xe9f00
type Ctx 0x400
  ptr 0x374 Arena
  u32 0x32c 0 5
  u32 0x348 0 9
# Block (0xe9f00 copy ctor reads other: +0xc flags, +0xa8 ctx, +0xac, +0xb8, +0xc0, +0xdc, +0x10c, +0x110)
type Ctx2 0x400
  ptr 0x374 Arena
  u32 0x348 0 9
func VRegInfo__ctor_12379c
  arg 0 ptr Buf
  arg 1 int 0 0xff
  arg 2 int 0 0xff
  arg 3 int 0 0x7f
  arg 4 ptr Ctx2
