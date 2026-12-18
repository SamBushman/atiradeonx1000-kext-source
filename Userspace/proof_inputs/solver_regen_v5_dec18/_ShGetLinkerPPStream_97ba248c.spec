# _ShGetLinkerPPStream block 97ba248c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRcf2c8373_N0 0x400
  ptr 0x0 SRcf2c8373_N1
type SRcf2c8373_N1 0x400
  fnq 0xc 0 0x1
func _ShGetLinkerPPStream
  arg 0 ptr SRcf2c8373_N0
# CALLRET at 0x97ba247c returns 0x1 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x0 indirect returns 0x1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97bb9100 __ZN14TGenericLinker17getPPStreamStringEv returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
