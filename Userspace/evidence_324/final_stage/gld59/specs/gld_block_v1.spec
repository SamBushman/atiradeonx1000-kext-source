# gld_block_v1.spec (fork G, Dec 18): Block__ctor_e9f00(this, other) with its 4 callees stubbed identically (compositional); types from gld_loop_v1.spec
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
# Block (0xe9f00 copy ctor reads other: +0xc flags, +0xa8 ctx, +0xac, +0xb8, +0xc0, +0xdc, +0x10c, +0x110)
type Blk 0x170
  ptr 0xa8 Ctx
  u32 0x0c 0 0xff
  rand 0xb8
  rand 0xc0
  rand 0xdc
  rand 0x10c
  rand 0x110
  rand 0x12c
  rand 0x134
  rand 0x138
  rand 0x13c
  rand 0x140
  rand 0x144
func Block__ctor_e9f00
  arg 0 ptr Blk
  arg 1 ptr Blk
