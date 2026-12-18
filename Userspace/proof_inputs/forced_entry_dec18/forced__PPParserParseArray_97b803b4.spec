# _PPParserParseArray block 97b803b4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
# UNALIGNED-BASE 0x4000ffeb: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR__PPParserParseArray_97b803b4_N0 0x40
func _PPParserParseArray
  arg 1 ptr SR__PPParserParseArray_97b803b4_N0
# STACK-DEPENDENT: the model needs these initial stack bytes (sp-relative at function entry): -0x110=5d - a real run only gets them from its stack fill (FNFUZZ_STACKFILL*), not from this spec
# CALLRET at 0x97b8033c returns 0x20 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b80368 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b80390 returns 0x2000000 (stubbed in the stock replay; the real callee decides in the differential)
# FORCED-ENTRY state (simulated differential): 1 of 6 guards on the way to block 97b803b4 are violated by this state; it exercises the function, it does not reach the block
