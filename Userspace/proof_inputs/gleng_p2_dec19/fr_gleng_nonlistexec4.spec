# Directed specs for the 4 stock-normal<20 non-ListExec GLEngine rows (fork F, Dec 19; decoded from the stock image). All four had a random int where a pointer is dereferenced at once. UNRUN (the emulator cannot take randfill/pick fields).
#  _gleCreateSurfaceLevel(r3 unused, r4 = level record: sth +4,+6,+8,+0xe,+0x10,+0x12, stb +0xa,+0xb, stw +0x14, sth +0xc; r5..r8 = shorts): arg1 = ptr to a 0x40 record.
#  _gleFreeTextureLevel(ctx, r4, r5 = level record): lbz 0xb(r5) & 8 -> bl 470ac + clear the flag (+ release call if nonzero), else bl 107e58(+0x14) (free); then +0x14 = 0, ret 1. arg2 = ptr to a record whose +0xb is 0 or 8 and +0x14 is 0 (a NULL free).
#  _gleCreateFuncCacheElem(r3 = list: +4 -> a node (stw elem,0(node)), r4 = count): malloc(count*4+0x20) (bl 3170), init through a call slot, link into the list. arg0 = ptr to a 0x20 record whose +4 points to a node, arg1 = count 1..32.
#  _glePolyArea(r3, r4 = float vertices at stride 0x100, r5 = count): reads floats at r4 + 0x100*i (+0,+4) for i < count: arg1 = ptr to a 0x400-byte float-range buffer, arg2 = 1..4.
type CSLVL 0x40
type FTLVL0 0x40
  set 0xb 0
  set 0x14 0
type FTLVL8 0x40
  set 0xb 8
  set 0x14 0
type FCNODE 0x40
type FCLIST 0x40
  ptr 0x4 FCNODE
type PAVERT 0x400
  randfill 0 0x400 0x40000000
type PXBUF 0x1000
  randfill 0 0x1000 256
type PXBO 0x80
  randfill 0 0x80 64
  u32 0x38 0 0x10000
  u32 0x30 0 64
  u32 0x40 0 1
type PXTEX 0xa00
  randfill 0 0x240 64
  u16 0xc0 1 8
  u16 0xc2 1 8
  pick 0xc4 0x30 0x70 0x31 0x71 0x20 0x60 0x21 0x61
  u16 0xc8 1 8
  pick 0xcc 0x19081401 0x19081406 0x19031401 0x80e10000 0x19071401 0x80e11401 0x19081403 0x80e01401
  u32 0xd0 0 64
  # the base-level image record of a texture target (level 0, face 0: record = object + 0x10 + 0xc4..): dimensions, flags, format/type pair, data offset; level range bytes 0, internal format +0x36
  u32 0x9c 0
  pick 0x34 0x1907 0 0x1908
  pick 0x88 0x83f0 0x83f1 0x8d64 0x1907
  u16 0xd8 1 8
  u16 0xda 1 8
  pick 0xdc 0x00010030 0x00010031 0x00010070 0x00010071 0x00010010 0x00010011
  pick 0xe4 0x19081401 0x19081406 0x19071401 0x19061401 0x19031401 0x19041401 0x19051401 0x19081403 0x80e11401
  u32 0xe8 0 64
type PXCTX 0x8c00
  randfill 0 0x8c00 64
  pick 0x4a10 0x80000000 0x80000000 0x80000000 0
  u32 0x53d4 0 0
  ptr 0x5154 PXTEX
  ptr 0x5158 PXTEX
  ptr 0x515c PXTEX
  ptr 0x5160 PXTEX
  ptr 0x5164 PXTEX
  ptr 0x52bc PXTEX
  ptr 0x52c0 PXTEX
  ptr 0x52c4 PXTEX
  ptr 0x52d4 PXTEX
  set 0x4a68 0
  ptr 0x4a68 PXBO 40
  set 0x4a6c 0
  ptr 0x4a6c PXBO 40
  pick 0x31e4 0 0x10000 0 0x10100
  u8 0x31c8 0 1
  u8 0x85a8 0 0
  u32 0x7574 0 0
func _gleCreateSurfaceLevel
  arg 0 ptr PXCTX
  arg 1 ptr CSLVL
  arg 2 pick 0 1 4 16 32
  arg 3 pick 0 1 4 16 32
  arg 4 pick 0 1 2 3
  arg 5 pick 0 1 2 3
func _gleFreeTextureLevel
  arg 0 ptr PXCTX
  arg 1 pick 0 1 2
  arg 2 ptr FTLVL0
func _gleFreeTextureLevel
  arg 0 ptr PXCTX
  arg 1 pick 0 1 2
  arg 2 ptr FTLVL0
func _gleFreeTextureLevel
  arg 0 ptr PXCTX
  arg 1 pick 0 1 2
  arg 2 ptr FTLVL8
func _gleCreateFuncCacheElem
  arg 0 ptr FCLIST
  arg 1 pick 1 2 4 8 16 32
func _glePolyArea
  arg 0 ptr PXCTX
  arg 1 ptr PAVERT
  arg 2 pick 1 2 3 4
