# ava_emit_textured_quad (stock VA 0x9ac0, 424 B): (cmdPtr, srcCoords, dstCoords, srcWidth, srcHeight) -> cmdPtr+0x16. srcCoords NULL (arm 1: unit UV) or a 4-float block (arm 2 @ stock 9b90: UV divided by the source size); fork F Dec 20.
type TQ_CMD 0x200
type TQ_SRC 0x40
  pick 0x0 0x3f800000 0x40000000 0x41200000
  pick 0x4 0x3f800000 0x42000000
  pick 0x8 0 0x40000000
  pick 0xc 0x3f800000 0x43800000
type TQ_DST 0x40
  pick 0x0 0 0x41200000
  pick 0x4 0x44000000 0x43800000
  pick 0x8 0 0x40800000
  pick 0xc 0x43f00000 0x43800000
func ava_emit_textured_quad
  arg 0 ptr TQ_CMD
  arg 1 ptr TQ_SRC
  arg 2 ptr TQ_DST
  arg 3 pick 1 16 640 720
  arg 4 pick 1 16 480 576
func ava_emit_textured_quad
  arg 0 ptr TQ_CMD
  arg 1 pick 0
  arg 2 ptr TQ_DST
  arg 3 pick 1 16 640 720
  arg 4 pick 1 16 480 576
