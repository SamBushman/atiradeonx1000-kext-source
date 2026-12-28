# glprog-independent spec for _glUniformMatrix4fvARB_CompExec (fork G, Dec 28): display-list ctx as the fam_gleng_compexec CX_CTXA/B, arg4 = typed matrix buffer (4 matrices x 0x40 bytes). RUN WITHOUT FNFUZZ_LISTCTX; FNFUZZ_FLOATARGS=1.
type CX_DATA 0x80
  randfill 0 0x80 0x40000000
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000
type CX_CTXA 0x5600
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
type CX_CTXB 0x5600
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

type UM4BUF 0x100
  randfill 0 0x100 0x40000000
func _glUniformMatrix4fvARB_CompExec
  arg 0 ptr CX_CTXA
  arg 1 pick 0 1 2 5 0x1700
  arg 2 pick 1 2 3 4
  arg 3 pick 0 1
  arg 4 ptr UM4BUF
func _glUniformMatrix4fvARB_CompExec
  arg 0 ptr CX_CTXB
  arg 1 pick 0 1 2 5 0x1700
  arg 2 pick 1 2 3 4
  arg 3 pick 0 1
  arg 4 ptr UM4BUF
