# _DumpTokenStream block 97b8ae54: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__DumpTokenStream_97b8ae54_N0 0x400
  set 0x8 0x40404040
type SR__DumpTokenStream_97b8ae54_N1 0x400
  set 0x0 0x40404040
func _DumpTokenStream
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 ptr SR__DumpTokenStream_97b8ae54_N0
gset SRD_a7b7c0ac &SR__DumpTokenStream_97b8ae54_N1
# CALLRET at 0x97b8aeb4 returns 0x3f,0x116 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8a778 _RewindTokenStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x3f: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bae28c _CPPDebugLogMsg returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x116: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b85c1c _GetAtomString returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
