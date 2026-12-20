# LaneBytes__buildSelectWordOfZeroLanes (stock f370c): (out 4 B, laneBytes word): all 16 zero/nonzero byte patterns over two alternatives. Stock returns arg0 (#390).
type LB_OUT 0x40
func LaneBytes__buildSelectWordOfZeroLanes
  arg 0 ptr LB_OUT
  arg 1 pick 0 0x01 0x0100 0x0101 0x010000 0x010001 0x010100 0x010101
func LaneBytes__buildSelectWordOfZeroLanes
  arg 0 ptr LB_OUT
  arg 1 pick 0x01000000 0x01000001 0x01000100 0x01000101 0x01010000 0x01010001 0x01010100 0x01010101
