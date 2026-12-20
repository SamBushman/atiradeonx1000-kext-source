# _glBegin_ListExec (stock 44004; unhit 44034: ctx+0x759c != 0 -> item word (mode) is read and _glBegin_Exec 1cacc(ctx, mode) runs) and _glIsFenceAPPLE_Exec (stock 65a1c; unhit 65a50: ctx+0x4a10 < 0 -> range lookup 3af50 on the list at ctx+0x543c+0x1000 = +0x643c, node {+0 next,+4 first id,+8 count}) (fork F, Dec 19). Types from fr_gleng_begin_isquery.spec. UNRUN.
type TCBLK 0x100
  randfill 0 0x100
type TCBUF 0x800
  randfill 0 0x800
type TCOBJ 0x200
  randfill 0 0x200
type BGT 0x1000
type BGH 0x8000
  u32 0x10 0 0
  ptr 0x14 BGT
  set 0x18 0x400
type BGCTX 0x8800
  pick 0x4a10 0 0x10000 0x20000 0x90000
  ptr 0x53e8 BGH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0
  set 0x759c 0x01000000
  set 0x4e1c 0x1c00
  ptr 0x468c TCBLK
  u8 0x4691 0 1
  u8 0x4664 0 1
  pick 0x5430 0 0 1
  set 0x50ac 0
  set 0x505c 0
  set 0x744c 0
  u8 0x2e54 0 0
  u8 0x3094 0 0
  pick 0x31c 0 0 0x15555 0x1000000 0x800000 0x10000000
  pick 0x310 0 0 1 2
  pick 0x314 0 0 1
  pick 0x318 0 0 1 2 3
  pick 0x320 0 0 1
  pick 0x324 0 0 1
  pick 0x328 0 0 1
  pick 0x32c 0 0 1
  pick 0x330 0 0 1
  pick 0x334 0 0 1
  pick 0x338 0 0 1
  pick 0x33c 0 0 1
  pick 0x340 0 0 1
  pick 0x344 0 0 1
  pick 0x85a6 0 0 0x01000100 0x01000000
  u8 0x7580 0 1
  u8 0x7581 0 1
  u8 0x759d 0 1
  fnrec3 0x4788
  rand 0x4688
  rand 0x4888
  pick 0x7574 0 0 0x501
  fnrec1 0x49e0
  fnrec1 0x49e4
  fnrec1 0x49e8
  fnrec1 0x49ec
  fnrec1 0x49f0
  fnrec1 0x49f4
  fnrec1 0x49f8
  fnrec1 0x49fc
  fnrec1 0x4a00
  fnrec1 0x4a04
type QNODE2 0x20
  set 0x4 100
  set 0x8 16
type QNODE1 0x20
  set 0x4 1
  set 0x8 8
  ptr 0x0 QNODE2
type QCTX 0x8000
  set 0x4a10 0xffff0000
  ptr 0x7440 QNODE1
type BLITEM 0x20
  pick 0x0 0 1 2 3 4 5 6 7
type FNODE2 0x20
  set 0x4 100
  set 0x8 16
type FNODE1 0x20
  set 0x4 1
  set 0x8 8
  ptr 0x0 FNODE2
type FCTX 0x8000
  set 0x4a10 0xffff0000
  ptr 0x643c FNODE1
func _glBegin_ListExec
  arg 0 ptr BGCTX
  arg 1 ptr BLITEM
func _glIsFenceAPPLE_Exec
  arg 0 ptr FCTX
  arg 1 pick 0 1 4 8 9 50 100 115 116 200
func _glIsFenceAPPLE_Exec
  arg 0 ptr FCTX
  arg 1 pick 2 3 5 7 101 110
