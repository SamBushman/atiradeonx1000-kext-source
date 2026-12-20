# ParseSymbolTable::FindGlobalSymbolByName (stock 97bbd7f8): same table; nodes carry +0x38 = 1 (global) so the compare is reached; NULL-name alternative.
# ParseSymbolTable layout (static, stock): table {+0 first, +4 last, +8 bucket array, +0x10 hash size, +0x14 count}; symbol {+4 next in bucket, +8 prev link, +0x14 name char*, +0x1c = sum of the name's chars, +0x20 strlen, +0x28 qualifier (-1 = wildcard in 97bba514), +0x38 global flag, +0x48}. Equality 97bba514: (+0x28 either -1 or equal AND +0x48 equal) then +0x1c, +0x20 equal and strcmp(+0x14) == 0.
# round 2: second table PSN whose symbols have the global flag +0x38 = 0: FindSymbolByName finds them, FindGlobalSymbolByName does not, so the two rows (each other's rot partner) now differ on those trials. PSN alternatives are listed twice (weight 2:1).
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

type SYN_bc 0x64
  str 0x14 bc
  set 0x1c 197
  set 0x20 2
  set 0x28 0xffffffff
  set 0x38 0
type SYN_a 0x64
  str 0x14 a
  set 0x1c 97
  set 0x20 1
  set 0x28 0xffffffff
  set 0x38 0
  ptr 0x4 SYN_bc 60
type BKN 0x10
  ptr 0x0 SYN_a 85
type PSN 0x40
  set 0x10 1
  ptr 0x8 BKN
  set 0x14 3

func ParseSymbolTable__FindGlobalSymbolByName
  arg 0 ptr PST
  arg 1 str a|bc|zz|a
func ParseSymbolTable__FindGlobalSymbolByName
  arg 0 ptr PSN
  arg 1 str a|bc|zz|a
func ParseSymbolTable__FindGlobalSymbolByName
  arg 0 ptr PSN
  arg 1 str a|bc|a
func ParseSymbolTable__FindGlobalSymbolByName
  arg 0 ptr PST
  arg 1 null
