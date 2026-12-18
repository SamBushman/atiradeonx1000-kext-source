# _PPParserGetInteger block 97b80424: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR1363c3fb_N0 0x400
func _PPParserGetInteger
  arg 0 pick 0x0
  arg 1 ptr SR1363c3fb_N0
# CALLOUT 0x97c20360 1 r4+0x0=0x00000000   (call #1 to 0x97c20360 stores these bytes at r4+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLRET at 0x97b803e8 returns 0x80100120 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x80100120: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
