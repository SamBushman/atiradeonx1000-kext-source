# _PPParserParseArray block 97b80394: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRe1e41d09_N0 0x400
  set 0x0 0x1
func _PPParserParseArray
  arg 0 pick 0x0
  arg 1 ptr SRe1e41d09_N0
# CALLOUT 0x97b7d288 2 r4+0x0=0x5b   (call #2 to 0x97b7d288 stores these bytes at r4+0x0: an out-parameter the path reads; fnfuzz OUT syntax /rK+OFF=HEX)
# CALLRET at 0x97b8033c returns 0x800 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b80368 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x800: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b803cc _PPParserGetInteger returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
