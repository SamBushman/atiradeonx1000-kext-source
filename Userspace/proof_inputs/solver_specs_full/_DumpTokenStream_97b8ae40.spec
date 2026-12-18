# _DumpTokenStream block 97b8ae40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _DumpTokenStream
# CALLRET at 0x97b8aeb4 returns 0x40,0x116 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x40: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x116: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
