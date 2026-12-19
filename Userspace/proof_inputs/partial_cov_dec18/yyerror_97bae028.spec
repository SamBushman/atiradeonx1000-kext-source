# yyerror block 97bae028: solver model (solve_reach.py, stock-replay verified); arena 0x40000000; one node per pointer target
type SR_yyerror_97bae028_N0 0x400
  ptr 0x0 SR_yyerror_97bae028_N1
type SR_yyerror_97bae028_N1 0x400
  ptr 0x2c SR_yyerror_97bae028_N1
func yyerror
  arg 0 pick 0x0
  arg 1 pick 0x0
  arg 2 pick 0x0
  arg 3 pick 0x0
  arg 4 pick 0x0
  arg 5 pick 0x0
  arg 6 pick 0x0
  arg 7 pick 0x0
# NEEDS-DATA-MAP: stock 0xa7b7c0a4 := 0x4000b014 (no rebuilt address found)
# INTERNAL-CALLEE 0x97b9a7c4 __ZN13TParseContext5errorEiPKcS1_S1_z returns 0x0: not an import: forced with FNFUZZ_STUBFN (direct) or a spec fnq slot (indirect)
