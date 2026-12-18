# _PPParserAttachString block 97b7cf40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR4ea6fe55_N0 0x400
func _PPParserAttachString
  arg 0 ptr SR4ea6fe55_N0
  arg 1 pick 0x400000
  arg 2 pick 0x0
# CALLRET at 0x97b7cef4 returns 0x4000c00a (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b7cf0c returns 0x8181c181 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=calloc:1:0x4000c00a,strlen:2:0x8181c181   (import callees: force these returns in an interposed (imp) run)
