# _PPParserMacroGetReplaceString block 97b85000: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR0760b508_N0 0x58
type SR0760b508_N1 0x10
  set 0x4 0x4000006e
# UNALIGNED-BASE 0x40000062: the model passes an unaligned pointer; the node below is allocated aligned, so this spec only approximates the state
type SR0760b508_N2 0x400
  ptr 0x2 SR0760b508_N0
  set 0xa 0x2020
func _PPParserMacroGetReplaceString
  arg 0 ptr SR0760b508_N1
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 ptr SR0760b508_N2
# CALLRET at 0x97b84fa4 returns 0x1,0x0 (stubbed in the stock replay; the real callee decides in the differential)
# CALLRET at 0x97b84fc0 returns 0x0 (stubbed in the stock replay; the real callee decides in the differential)
# FNFUZZ_FAULT=strlen:1:0x1,strlen:2:0x0,strncmp:1:0x0   (import callees: force these returns in an interposed (imp) run)
