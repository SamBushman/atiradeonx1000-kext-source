# _PPParserMacroGetReplaceString block 97b84fc4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR__PPParserMacroGetReplaceString_97b84fc4_N0 0x400
type SR__PPParserMacroGetReplaceString_97b84fc4_N1 0x10
  set 0x4 0x4000efba
type SR__PPParserMacroGetReplaceString_97b84fc4_N2 0x40
  ptr 0x1 SR__PPParserMacroGetReplaceString_97b84fc4_N0
func _PPParserMacroGetReplaceString
  arg 0 ptr SR__PPParserMacroGetReplaceString_97b84fc4_N1
  arg 3 ptr SR__PPParserMacroGetReplaceString_97b84fc4_N2
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0   (import callees: force these returns in an interposed (imp) run)
