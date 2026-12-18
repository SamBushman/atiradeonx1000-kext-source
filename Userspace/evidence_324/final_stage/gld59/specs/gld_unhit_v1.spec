# gld_unhit_v1.spec (fork G, Dec 18): the unhit blocks that are ordinary code.
# Lane__remapValue(kind, lane): kinds 0x16/0x17 (and others) x lanes 0/1 (and others) reach all its blocks.
# LoopHeader/LoopFooter deleting dtors: this==NULL: the vtable word store `stw r2,0(r3)` precedes the NULL test (stock 1cdfe4..1ce00c), so a NULL this is only reachable with page zero mapped (FNFUZZ_MAPZERO=1); this is NULL 50% of the trials.
type Obj 0x400
  randfill 0x0 0x400 4096
func Lane__remapValue
  arg 0 pick 0x15 0x16 0x16 0x17 0x17 0x18
  arg 1 pick 0 1 2
func LoopHeader__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopFooter__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
# LoopHeader__verify (e86f0): this+0x98 -> list header (+8 = first element), elements linked through +8, each with flags +0x14 bit0, vtable (slots 0x34/0x38/0x78 return 0/1, 0x3c), +0x88 -> info whose +8 is 0x8e or not; tail call Block__verify (e84fc/fa660) stubbed identically.
type VT 0x100
  fnq 0x34 0 0 1
  fnq 0x38 1 0 1
  fnq 0x78 2 0 1
  fnq 0x3c 3 0
type Info 0x40
  pick 0x8 0x8e 0x1 0x2
type Node 0x100
  ptr 0x0 VT
  u32 0x14 0 3
  ptr 0x88 Info
type Hd 0x40
  list 0x8 Node 0 4 8
type Blk2 0x200
  ptr 0x98 Hd
func LoopHeader__verify
  arg 0 ptr Blk2
