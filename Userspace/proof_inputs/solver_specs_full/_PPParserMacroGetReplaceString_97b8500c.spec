# _PPParserMacroGetReplaceString block 97b8500c: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserMacroGetReplaceString_97b8500c_N0 0x400
type SR__PPParserMacroGetReplaceString_97b8500c_N1 0x10
  ptr 0x4 SR__PPParserMacroGetReplaceString_97b8500c_N3
type SR__PPParserMacroGetReplaceString_97b8500c_N2 0x400
  ptr 0x3 SR__PPParserMacroGetReplaceString_97b8500c_N0
type SR__PPParserMacroGetReplaceString_97b8500c_N3 0x40
  set 0x0 0x20200000
func _PPParserMacroGetReplaceString
  arg 0 ptr SR__PPParserMacroGetReplaceString_97b8500c_N1
  arg 2 ptr SR__PPParserMacroGetReplaceString_97b8500c_N0
  arg 3 ptr SR__PPParserMacroGetReplaceString_97b8500c_N2
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b84fc0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0,strncmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
