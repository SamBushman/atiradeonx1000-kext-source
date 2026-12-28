# fork G, Dec 28: valid-input graph spec for AliveSymbol(intermSymbol, intermTraverser) (stock 0x97ba0514, 76 bytes). NOT natively run.
# Stock: rr = (**(*(sym) + 0x44))(sym); if (rr == trav[0x34]) trav[0x30] = 1; return rr.  Old runs: stock-normal 0/100 (random arg0 -> fault).
type VT0 0x100
  fnrec 0x44          # virtual getQualifier-like call returns 0 (fnrec)
type VTA 0x100
  fnreca 0x44         # returns its first argument (the symbol pointer): never equal to a small trav+0x34 value
type SYM0 0x40
  ptr 0x0 VT0
type SYMA 0x40
  ptr 0x0 VTA
type TRAV 0x40
  pick 0x30 0 1
  pick 0x34 0 0 1 2   # 0 matches fnrec's 0 (store branch), 1/2 do not
func AliveSymbol
  arg 0 ptr SYM0
  arg 1 ptr TRAV
func AliveSymbol
  arg 0 ptr SYMA
  arg 1 ptr TRAV
