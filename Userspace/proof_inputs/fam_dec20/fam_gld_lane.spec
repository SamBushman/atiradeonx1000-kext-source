# FAMILY spec: GLDriver Lane*/laneMask*/lanesToRgbMask plain-value rows with no ledger row (fork F Dec 28). Rows: Lane__isValid, Lane__remapValue, lanesToRgbMask, LoopFooter__getKindName, LaneStack__topFitsLaneCount, laneBytes__mapTwoThreeToOne, laneMask__fromSelectBytes, laneMask__fromUsedLanes. Lane words are 4 selector bytes (valid 0..3, 0xff = unused). NOT emulator-measured unless fam_gld_lane.measure.tsv says so.
type LN_OUT 0x40 share
  randfill 0 0x40 0x40
type LN_ARR 0x40 share
  pick 0x0 0 1 2 3 4 0x01010101 0xff010203 0x0001ff03 0xffffffff 0x00ffffff 0x01ffffff 0x02020202 0x03030303 0x7f000000
  pick 0x4 0 1 2 3 4 0x01010101 0xff010203 0x0001ff03 0xffffffff 0x00ffffff 0x01ffffff 0x02020202 0x03030303 0x7f000000
  pick 0x8 0 1 2 3 4 0x01010101 0xff010203 0x0001ff03 0xffffffff 0x00ffffff 0x01ffffff 0x02020202 0x03030303 0x7f000000
  pick 0xc 0 1 2 3 4 0x01010101 0xff010203 0x0001ff03 0xffffffff 0x00ffffff
type LN_STK 0x40 share
  u32 0x4 1 4
  ptr 0x8 LN_ARR

func Lane__isValid
  arg 0 pick 0 1 2 3 4 5 0x100 0xffffffff
func Lane__remapValue
  arg 0 pick 0 1 0x15 0x16 0x17 0x18 0xffffffff
  arg 1 pick 0 1 2 3 4 0xffffffff
func lanesToRgbMask
  arg 0 pick 0 1 0x00ffffff 0xff00ffff 0xffff00ff 0xffffff00 0x01010101 0xffffffff 0x00000100 0x00010000 0x01000000
func LoopFooter__getKindName
func LaneStack__topFitsLaneCount
  arg 0 ptr LN_STK
  arg 1 pick 0 1 2 3 4 5 6 0x01010101 0xff010203 0xffffffff
func laneBytes__mapTwoThreeToOne
  arg 0 ptr LN_OUT
  arg 1 pick 0 1 2 3 4 0x02020202 0x03030303 0x01020302 0xff020304 0x04030201 0xffffffff
func laneMask__fromSelectBytes
  arg 0 ptr LN_OUT
  arg 1 pick 0 0x00010203 0x03020100 0x01010101 0xff010203 0x04030201 0xffffffff 0x00ff0003 0x03ff0102
  arg 2 pick 0 1 2 3 4 5 0xffffffff
func laneMask__fromUsedLanes
  arg 0 ptr LN_OUT
  arg 1 pick 0 0x00010203 0x03020100 0x01010101 0xff010203 0x04030201 0xffffffff 0x00ff0003 0x03ff0102
