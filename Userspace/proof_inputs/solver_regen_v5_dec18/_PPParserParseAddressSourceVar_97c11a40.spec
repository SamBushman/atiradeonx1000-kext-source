# _PPParserParseAddressSourceVar block 97c11a40: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRa0beee5f_N0 0x400
type SRa0beee5f_N1 0x400
  set 0xc 0xffffffff
func _PPParserParseAddressSourceVar
  arg 0 ptr SRa0beee5f_N0
  arg 1 pick 0x0
# CALLRET at 0x97c11a08 returns 0x2000 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97c11a20 returns 0x4000ffe0 (stubbed in the stock replay; the real callee decides in the differential)
# INTERNAL-CALLEE 0x97b7d288 _PPParserGetPart returns 0x2000: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
# INTERNAL-CALLEE 0x97b7eb48 _PPParserScopeFindIdentifier returns *SRa0beee5f_N1: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
