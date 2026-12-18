# _PPParserMacroGetReplaceString block 97b8500c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SRf502b546_N0 0x14
  set 0x0 0x20200000
type SRf502b546_N1 0x10
  ptr 0x4 SRf502b546_N0
# UNALIGNED-BASE 0x4000001e: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SRf502b546_N2 0x400
  ptr 0x2 SRf502b546_N0
func _PPParserMacroGetReplaceString
  arg 0 ptr SRf502b546_N1
  arg 1 pick 0x0
  arg 2 ptr SRf502b546_N0
  arg 3 ptr SRf502b546_N2
# CALLRET at 0x97b84fa4 returns 0x2000,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b84fc0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x2000,strlen:2:0x0,strncmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
