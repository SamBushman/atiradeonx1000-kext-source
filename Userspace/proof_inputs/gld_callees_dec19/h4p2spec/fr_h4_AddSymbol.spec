# ParseSymbolTable::AddSymbol (stock 97bbc480): PST2 has a tail (+4) in 50% of trials (first-symbol arm vs append arm) and a bucket array whose slot 0 is empty or holds a chain; arg1 = new symbol.
# ParseSymbolTable layout (static, stock): table {+0 first, +4 last, +8 bucket array, +0x10 hash size, +0x14 count}; symbol {+4 next in bucket, +8 prev link, +0x14 name char*, +0x1c = sum of the name's chars, +0x20 strlen, +0x28 qualifier (-1 = wildcard in 97bba514), +0x38 global flag, +0x48}. Equality 97bba514: (+0x28 either -1 or equal AND +0x48 equal) then +0x1c, +0x20 equal and strcmp(+0x14) == 0.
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
type QA 0x64
  str 0x14 a
  set 0x1c 97
  set 0x20 1
  set 0x28 0xffffffff
  set 0x38 1
type QBC 0x64
  str 0x14 bc
  set 0x1c 197
  set 0x20 2
  set 0x28 0xffffffff
  set 0x38 1
type QZZ 0x64
  str 0x14 zz
  set 0x1c 244
  set 0x20 2
  set 0x28 0xffffffff
  set 0x38 1
type PST2 0x40
  set 0x10 1
  ptr 0x8 BKT
  ptr 0x4 SYM_a 50
  set 0x14 3
func ParseSymbolTable__AddSymbol
  arg 0 ptr PST2
  arg 1 ptr QA
func ParseSymbolTable__AddSymbol
  arg 0 ptr PST2
  arg 1 ptr QZZ
