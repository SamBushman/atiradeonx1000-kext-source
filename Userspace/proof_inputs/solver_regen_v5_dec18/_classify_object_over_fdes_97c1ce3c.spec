# _classify_object_over_fdes block 97c1ce3c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdffc7ba9_N0 0x18
  set 0x0 0x10
  set 0x14 0x4000
type SRdffc7ba9_N1 0x400
  ptr 0x0 SRdffc7ba9_N1
type SRdffc7ba9_N2 0x400
  set 0x14 0x4
func _classify_object_over_fdes
  arg 0 ptr SRdffc7ba9_N2
  arg 1 ptr SRdffc7ba9_N0
# CALLRET at 0x97c1ce30 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c1c498 _read_encoded_value_with_base returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97c1c3a4 _size_of_encoded_value returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
