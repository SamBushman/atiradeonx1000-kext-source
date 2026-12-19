# gld_operand_v3.spec (v1 + Block__dtor_ea270)
# gld_operand_v1.spec (fork G, Dec 18): IRInst__getOperandRecord / getOperandSource / Vector__elementRefGrow / Arena__free (+ partner rows for the rotated controls).
# IRInst: +0x8c.. = 5 operand records (stride 0x18, returned by address, not dereferenced for index < 5), +0x118 = vector header of the extra operands.
# Vector header (Vector__elementRefGrow): +0 capacity (>=1), +4 count, +8 data, +0xc arena.
type Buf 0x8000
type Arena 0x40
  ptr 0x08 Buf
  set 0x10 0xfffffff0
  u32 0x28 0 1
  rand 0x14
type Data 0x400
  randfill 0x0 0x400 4096
type VecH 0x20
  u32 0x00 1 8
  u32 0x04 0 8
  ptr 0x08 Data
  ptr 0x0c Arena
type Inst 0x200
  randfill 0x0 0x200 4096
  ptr 0x118 VecH
func IRInst__getOperandRecord
  arg 0 ptr Inst
  arg 1 int 0 14
func IRInst__getOperandSource
  arg 0 ptr Inst
  arg 1 int 0 14
func Vector__elementRefGrow
  arg 0 ptr VecH
  arg 1 int 0 20
func Vector__insertAt
  arg 0 ptr VecH
  arg 1 int 0 6
func Arena__free
  arg 0 ptr Arena
  arg 1 int 0 0xff
func Arena__allocZeroed
  arg 0 ptr Arena
  arg 1 int 0 0xff
# Block__dtor_ea270(this): this[0x35,0x34,0x3d,0x3e,0x31] = vector headers (obj+4): header +8 = data, +0xc = arena, and the word at header-4 = the header block's own arena (Arena__free(arena, ptr) real);
# this+0x90 (0x24*4) is a DListNode list passed to DListNode__clear (stubbed identically, constant 0)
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
type Obj 0x200
  randfill 0x0 0x200 4096
  ptr 0xd4 HdrBlk 70 4
  ptr 0xd0 HdrBlk 70 4
  ptr 0xf4 HdrBlk 70 4
  ptr 0xf8 HdrBlk 70 4
  ptr 0xc4 HdrBlk 70 4
func Block__dtor_ea270
  arg 0 ptr Obj
