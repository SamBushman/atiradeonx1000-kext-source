# _gleCreateColorTableLevel (stock 0x103454) directed spec (fork F, Dec 19). Decoded: r3 ctx, r4 = pointer to a state record (46fe8 reads its short +0x3e and compares with 0x85bd), r5 = level record to fill (stb +0xa/+0xb, sth +4..+0x12, stw +0x14: a random int here faults at once = the stock-normal 2), r6 = format (0xd24f4: 1,2,4,0x803b..0x805b,0x1906-0x190a...), r7 = width (0 -> straight to the clear block 1034f8), r10 = flag (nonzero -> bl 46fe8(ctx, r4, level); nonzero result -> 1034e4/set +0xb |= 0x10; zero -> 1034f8). arg7 = r10. UNRUN.
type CTLVL 0x40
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
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 1 2 4
  arg 4 pick 1 2 4 8 16
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 1
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 1 2 4
  arg 4 pick 0 1
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 0 1 1
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 0x1906 0x1907 0x1908 0x1909 0x190a
  arg 4 pick 1 2 4 8 16
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 1
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 0x1906 0x1907 0x1908 0x1909 0x190a
  arg 4 pick 0 1
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 0 1 1
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 0x803b 0x803e 0x8040 0x8055 0x805b
  arg 4 pick 1 2 4 8 16
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 1
func _gleCreateColorTableLevel
  arg 0 ptr PXCTX
  arg 1 ptr PXTEX
  arg 2 ptr CTLVL
  arg 3 pick 0x803b 0x803e 0x8040 0x8055 0x805b
  arg 4 pick 0 1
  arg 5 pick 0 1
  arg 6 pick 0 1
  arg 7 pick 0 1 1
