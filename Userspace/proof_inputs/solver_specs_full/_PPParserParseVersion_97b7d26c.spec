# _PPParserParseVersion block 97b7d26c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserParseVersion_97b7d26c_N0 0x40
  set 0x19 0x40
func _PPParserParseVersion
  arg 0 ptr SR__PPParserParseVersion_97b7d26c_N0
# CALLRET at 0x97b7d1e0 returns 0x4000000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b7d248 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=memcmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x4000000: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
