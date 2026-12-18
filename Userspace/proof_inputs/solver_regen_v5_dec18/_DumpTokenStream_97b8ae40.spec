# _DumpTokenStream block 97b8ae40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
func _DumpTokenStream
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 pick 0x0
# CALLRET at 0x97b8aeb4 returns 0x29,0x116 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8a778 _RewindTokenStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x29: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae28c _CPPDebugLogMsg returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x116: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
