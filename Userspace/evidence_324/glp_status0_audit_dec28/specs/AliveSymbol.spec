# fork G, Dec 28 rev 3: AliveSymbol(sym, trav) stock 0x97ba0514. rev 2 used `fnrec`/`fnreca`: those host callbacks are NOT allowed by the harness wild-branch guard (only import stubs and fnq callbacks are), so every stock trial ended st=31 (d_h8s). rev 3 uses fnq (OFF IDX V1..: callback IDX returns one of the values).
# AliveSymbol: rr = (*sym->vtbl[0x44])(sym); if (rr == trav[0x34]) trav[0x30] = 1; return rr.  Partners RemoveSymbol / RemoveConstantUnion (sig pp, tail-call vtbl+0x30) run safely on the same graph and return the slot-0x30 value, which differs from the slot-0x44 value.
type ASVT 0x100
  fnq 0x30 1 0 1 7
  fnq 0x44 2 0 1 2
  fnq 0x8 3 0 1
  fnq 0x1c 4 0 1
type ASSYM 0x40
  ptr 0x0 ASVT
type ASTRAV 0x40
  pick 0x30 0 1
  pick 0x34 0 1 2
func AliveSymbol
  arg 0 ptr ASSYM
  arg 1 ptr ASTRAV
