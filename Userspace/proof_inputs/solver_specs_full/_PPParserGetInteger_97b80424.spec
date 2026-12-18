# _PPParserGetInteger block 97b80424: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserGetInteger_97b80424_N0 0x40
func _PPParserGetInteger
  arg 1 ptr SR__PPParserGetInteger_97b80424_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x20=00 -0x1f=00 -0x1e=00 -0x1d=00 - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97b803e8 returns 0x80100120 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x80100120: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
