# _PPParserParseEnd block 97b821c0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _PPParserParseEnd
# CALLRET at 0x97b82174 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b82194 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b821b0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=memcmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
