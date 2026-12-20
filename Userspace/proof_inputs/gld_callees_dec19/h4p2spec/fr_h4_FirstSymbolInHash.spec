# ParseSymbolTable::FirstSymbolInHash (stock 97bbd7d8) valid-input spec (fork F, Dec 19, h4P2 round 2): table of fr_h4_FindSymbolByName.spec (hash size +0x10 = 1, bucket array +8). arg1 = hash 0 (any hash maps to bucket 0; 0 also keeps NextSymbolInHash (parseSymbol = arg1, returns 0 for NULL) a safe rot partner). Row result: bucket head (SYM_a, 85%) or 0.
type SYM_bc 0x64
  str 0x14 bc
  set 0x1c 197
  set 0x20 2
  set 0x28 0xffffffff
  set 0x38 1
type SYM_a 0x64
  str 0x14 a
  set 0x1c 97
  set 0x20 1
  set 0x28 0xffffffff
  set 0x38 1
  ptr 0x4 SYM_bc 60
type BKT 0x10
  ptr 0x0 SYM_a 85
type PST 0x40
  set 0x10 1
  ptr 0x8 BKT
  set 0x14 3
func ParseSymbolTable__FirstSymbolInHash
  arg 0 ptr PST
  arg 1 pick 0
