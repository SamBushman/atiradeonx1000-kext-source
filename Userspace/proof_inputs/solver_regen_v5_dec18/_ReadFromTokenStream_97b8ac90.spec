# _ReadFromTokenStream block 97b8ac90: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf63c2f4c_N0 0x400
type SRf63c2f4c_N1 0x400
  ptr 0x0 SRf63c2f4c_N0
func _ReadFromTokenStream
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 pick 0x0
gset SRD_a7b7c0a4 &SRf63c2f4c_N1
# CALLRET at 0x97b8ac30 returns 0x40000000 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=malloc:1:*SRf63c2f4c_N0   (import callees: force these returns in an interposed (imp) run)
# INTERNAL-CALLEE 0x97b8a778 _RewindTokenStream returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
