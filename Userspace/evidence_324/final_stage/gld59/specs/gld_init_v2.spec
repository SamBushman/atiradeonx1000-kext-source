# gld_init_v1.spec (fork G, Dec 18): LoopInfo__init(this, blk) (stock 12ba58, head 12... piece). Callees stubbed identically: e79dc (head f9a00) returns 2; 105594 (head 119550) returns a fresh XT node (a register-source object: +0x15c bit0, +0x1c == 3, +0x20 the counter value).
type Obj 0x400
  randfill 0x0 0x400 4096
type XT 0x200
  set 0x15c 0x01000000
  pick 0x1c 3 3 1
  pick 0x20 0xff 0xffff 5
type Info2 0x40
  pick 0x8 0x81 0x81 0x1
type Node2 0x100
  u32 0x14 0 3
  ptr 0x88 Info2
type Hd2 0x40
  list 0x8 Node2 0 4 8
type Lb 0x200
  pick 0x13c 0 0 0 1
  u32 0x138 0 4
  ptr 0x98 Hd2
func LoopInfo__init
  arg 0 ptr Obj
  arg 1 ptr Lb
