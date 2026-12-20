# _glColor3d_CompExec (stock 0x5a820, head 0x64600, sig iddd -> v), v2 (Dec 20): uses ONLY the ctx constructs of the credited gleng_p2_dec19/fr_gleng_vcompexec.spec (VXLVCTX: list header VXLH at +0x53e8 with space so the vertex-slot call 392ec takes its fast path, fnrecw/fnrecp function records, u8 byte field). v1 used `set 0x4df8` and `fnq 0x4de0`, which j99 shows were not applied (arena zero at +0x4df8); `u8 0x4df8 1 1` / `fnrecp 0x4de0` are the forms the credited specs use. NOT emulator-verified (the emulator has no fnrecw/fnrecp/u8-range support); the v1 emulator run proved only that with the byte nonzero the bctr arm 5a810 follows 5a7e4. Alt A: byte = 1 (bctr arm); alt B: byte = 0 (beqlr arm). Float args come from FNFUZZ_FLOATARGS.
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000
type C3_CTXA 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 1 1
  u16 0x4a10 0 65535
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
type C3_CTXB 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 0
  u16 0x4a10 0 65535
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
func _glColor3d_CompExec
  arg 0 ptr C3_CTXA
func _glColor3d_CompExec
  arg 0 ptr C3_CTXB
