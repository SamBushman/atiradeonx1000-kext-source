# spec for _glDeleteLists_Exec (fork G, Dec 28): negative-mode ctx, range < 0 with error word 0 / nonzero reaches 4362c / 43638; range 0 and small positive ranges as controls (positive range calls helper 0x201d4 with the list table, lock byte 0/1).
type DLTAB 0x8100
  u8 0x8024 0 1
type DLCTX 0x8700
  u16 0x4a10 0x8000 0xffff
  pick 0x7574 0 0x502
  ptr 0x5148 DLTAB
type DLCTXP 0x8700
  u16 0x4a10 0 0x7fff
  pick 0x7574 0 0x502
func _glDeleteLists_Exec
  arg 0 ptr DLCTX
  arg 1 pick 0 1 2 0xffffffff
  arg 2 pick 0xffffffff 0xfffffffe 0x80000000 0
func _glDeleteLists_Exec
  arg 0 ptr DLCTX
  arg 1 pick 0 1 2
  arg 2 pick 0 1 2 4
func _glDeleteLists_Exec
  arg 0 ptr DLCTXP
  arg 1 pick 0 1
  arg 2 pick 0 1 0xffffffff
