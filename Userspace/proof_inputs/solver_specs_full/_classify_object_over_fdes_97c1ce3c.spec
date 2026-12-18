# _classify_object_over_fdes block 97c1ce3c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRdffc7ba9_N0 0x2fc
  ptr 0x0 SRdffc7ba9_N0
type SRdffc7ba9_N1 0x400
# UNALIGNED-BASE 0x4000f8fa: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SRdffc7ba9_N2 0x40
  set 0x2 0x8020000
func _classify_object_over_fdes
  arg 0 ptr SRdffc7ba9_N1
  arg 1 ptr SRdffc7ba9_N2
# CALLRET at 0x97c1ce30 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97c1c3a4 _size_of_encoded_value returns 0x0: not an import, FNFUZZ_FAULT cannot force it; poke the state it reads (see its decompile) or run with the spec
