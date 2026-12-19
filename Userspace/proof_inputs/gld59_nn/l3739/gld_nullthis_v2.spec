# gld_nullthis_v2.spec (fork G, Dec 18): LoopHeader/LoopFooter deleting dtors with the REAL Block__dtor_ea270 (closed) and the real DListNode__clear: this = obj+4 (NULL in 50% of the trials), word at this-4 = the arena of the block (Arena__free(arena, this-4)), this[0x35,0x34,0x3d,0x3e,0x31] = vector headers (obj+4+...), list at this+0x90 empty (sentinel this+0x9c).
type ArenaS 0x40
  u32 0x28 0 1
  rand 0x14
  rand 0x08
type DataS 0x40
  randfill 0x0 0x40 4096
type HdrBlk 0x20
  ptr 0x00 ArenaS
  ptr 0x0c DataS
  ptr 0x10 ArenaS
type ObjR 0x200
  randfill 0x0 0x200 4096
  ptr 0x00 ArenaS
  ptr 0xd8 HdrBlk 70 4
  ptr 0xd4 HdrBlk 70 4
  ptr 0xf8 HdrBlk 70 4
  ptr 0xfc HdrBlk 70 4
  ptr 0xc8 HdrBlk 70 4
  self 0x9c 0xa0
func LoopHeader__deleting_dtor
  arg 0 ptr ObjR 50 4
  arg 1 int 0 1
func LoopFooter__deleting_dtor
  arg 0 ptr ObjR 50 4
  arg 1 int 0 1
