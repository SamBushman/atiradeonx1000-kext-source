# _DumpTokenStream block 97b8ae54: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__DumpTokenStream_97b8ae54_N0 0x40
  set 0x8 0x40404040
func _DumpTokenStream
  arg 2 ptr SR__DumpTokenStream_97b8ae54_N0
gset SRD_a7b7c0ac 0x4000b004
# CALLRET at 0x97b8aeb4 returns 0x3f,0x116 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x3f: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
# INTERNAL-CALLEE 0x97b8a794 _ReadToken returns 0x116: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
