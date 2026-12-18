# _PPParserMacroGetReplaceString block 97b84fc4: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR41164ae1_N0 0x400
type SR41164ae1_N1 0x10
  set 0x4 0x4000ef6d
# UNALIGNED-BASE 0x40007bea: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR41164ae1_N2 0x400
  ptr 0x2 SR41164ae1_N0
func _PPParserMacroGetReplaceString
  arg 0 ptr SR41164ae1_N1
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 ptr SR41164ae1_N2
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0   (import callees: force these returns in an interposed (imp) run)
