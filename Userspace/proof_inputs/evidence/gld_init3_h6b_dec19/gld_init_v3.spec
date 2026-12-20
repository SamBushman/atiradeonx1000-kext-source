# gld_init_v3.spec (fork G, Dec 19): LoopInfo__init(this, blk) with the REAL callees (no stubs): Block__predecessorCount and IRInst__getOperandSource/getOperandRecord run.
# Block__predecessorCount(block) = *(*(block+0xd4)+4): +0xd4 -> Pc with +4 == 2 (mostly).
# IRInst__getOperandSource(inst,1): operand record = inst+0x8c+1*0x18 = inst+0xa4 (index < 5 is by address, not dereferenced); source = *(inst+0xa8) -> XT.
type Obj 0x400
  randfill 0x0 0x400 4096
type XT 0x200
  set 0x15c 0x01000000
  pick 0x1c 3 3 1
  pick 0x20 0xff 0xffff 5
type Info2 0x40
  pick 0x8 0x81 0x81 0x1
type Node3 0x100
  u32 0x14 0 3
  ptr 0x88 Info2
  ptr 0xa8 XT
type Hd3 0x40
  list 0x8 Node3 0 4 8
type Pc 0x10
  pick 0x4 2 2 1
type Lb 0x200
  ptr 0xd4 Pc
  pick 0x13c 0 0 0 1
  u32 0x138 0 4
  ptr 0x98 Hd3
func LoopInfo__init
  arg 0 ptr Obj
  arg 1 ptr Lb
