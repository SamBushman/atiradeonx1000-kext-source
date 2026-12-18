# _PPParserMacroGetReplaceString block 97b84fb0: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR5f60bfb9_N0 0x400
type SR5f60bfb9_N1 0x258
  set 0x0 0x20200000
type SR5f60bfb9_N2 0x10
  ptr 0x4 SR5f60bfb9_N1
# UNALIGNED-BASE 0x40007fde: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR5f60bfb9_N3 0x400
  ptr 0x2 SR5f60bfb9_N0
func _PPParserMacroGetReplaceString
  arg 0 ptr SR5f60bfb9_N2
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 ptr SR5f60bfb9_N3
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0   (import callees: force these returns in an interposed (imp) run)
