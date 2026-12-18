# _PPParserAttachString block 97b7cf40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserAttachString_97b7cf40_N0 0x40
func _PPParserAttachString
  arg 0 ptr SR__PPParserAttachString_97b7cf40_N0
  arg 1 pick 0x1
# CALLRET at 0x97b7cef4 returns 0x40000001 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b7cf0c returns 0x81818181 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=calloc:1:0x40000001,strlen:2:0x81818181   (import callees: force these returns in an interposed (imp) run)
