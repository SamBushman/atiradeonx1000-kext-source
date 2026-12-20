# LaneInfo__ctor_10e7b8 (stock 10e7b8, 92 B): (laneInfo out 0x40 B, source) -> RegKind__laneSourceCount(*(source+0x13c)); +0x13c picks regKind 0x18 (3), 5 (N->1), 0x16 (W->2), 3/0 (0).
type LI_OUT 0x80
type LI_SRC 0x200
  pick 0x13c 0x18 5 0x16 3 0
func LaneInfo__ctor_10e7b8
  arg 0 ptr LI_OUT
  arg 1 ptr LI_SRC
