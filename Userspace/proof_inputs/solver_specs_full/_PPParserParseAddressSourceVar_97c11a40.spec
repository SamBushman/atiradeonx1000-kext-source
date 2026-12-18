# _PPParserParseAddressSourceVar block 97c11a40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserParseAddressSourceVar_97c11a40_N0 0x40
func _PPParserParseAddressSourceVar
  arg 0 ptr SR__PPParserParseAddressSourceVar_97c11a40_N0
# CALLRET at 0x97c11a08 returns 0x200 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c11a20 returns 0x4000ffe3 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x200: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b7eb48 _PPParserScopeFindIdentifier returns 0x4000ffe3: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
