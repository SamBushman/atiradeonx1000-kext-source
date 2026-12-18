# _PPParserMacroGetReplaceString block 97b84fb0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserMacroGetReplaceString_97b84fb0_N0 0x10
  set 0x2 0x4000
  set 0x6 0xe0000
type SR__PPParserMacroGetReplaceString_97b84fb0_N1 0x40
  set 0x0 0x4000
func _PPParserMacroGetReplaceString
  arg 0 ptr SR__PPParserMacroGetReplaceString_97b84fb0_N0
  arg 3 ptr SR__PPParserMacroGetReplaceString_97b84fb0_N1
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0   (import callees: force these returns in an interposed (imp) run)
