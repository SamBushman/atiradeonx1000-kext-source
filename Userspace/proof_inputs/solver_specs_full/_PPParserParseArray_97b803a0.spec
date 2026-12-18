# _PPParserParseArray block 97b803a0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserParseArray_97b803a0_N0 0x40
func _PPParserParseArray
  arg 1 ptr SR__PPParserParseArray_97b803a0_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x110=5b - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97b8033c returns 0x800 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b80368 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b80390 returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x800: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b803cc _PPParserGetInteger returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x1: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
