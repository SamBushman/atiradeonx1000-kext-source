# spec for _glBindVertexArrayEXT_Exec (fork G, Dec 28): negative-mode ctx (0x4a10), lock byte (P+0x8024) 0/1, ONE shared vertex-array object that is both the current object (ctx+0x4a60), the default (ctx+0x4a64) and hash node for name 1 (P+0x5018), so the state-flush helper 0x1cd8c is skipped. RUN WITH FNFUZZ_FLOATARGS=1, no LISTCTX.
type BVOBJ 0x440 share
  set 4 1
  set 8 1
type BVTAB 0x8100
  u8 0x8024 0 1
  ptr 0x5018 BVOBJ
type BVCTX 0x8700
  u16 0x4a10 0x8000 0xffff
  ptr 0x5148 BVTAB
  ptr 0x4a64 BVOBJ
  ptr 0x4a60 BVOBJ
  u8 0x8584 0 3
type BVCTXP 0x8700
  u16 0x4a10 0 0x7fff
  pick 0x7574 0 0x502
func _glBindVertexArrayEXT_Exec
  arg 0 ptr BVCTX
  arg 1 pick 0 1 1
func _glBindVertexArrayEXT_Exec
  arg 0 ptr BVCTXP
  arg 1 pick 0 1
