# _PPParserParseVersion block 97b7d258: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR86e13869_N0 0x400
func _PPParserParseVersion
  arg 0 ptr SR86e13869_N0
# CALLRET at 0x97b7d1e0 returns 0x1000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b7d248 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=memcmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x1000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
