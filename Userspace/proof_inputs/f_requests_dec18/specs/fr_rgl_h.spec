# ParseSymbol::ResolveOpenGLType: random-combination spec h (basic types 9..15 and 0, i.e. the remaining jump-table cases, + the early-out), 100 trials
type FRRVT 0x100
  fnq 0x20 0 0 9 10 11 12 13 14 15
  fnq 0x2c 1 1 2 3 4 5
  fnq 0x34 2 0 1
  fnq 0x38 3 0 0 1
type FRRTY 0x40
  ptr 0x0 FRRVT
type FRRTHIS 0x80
  ptr 0xc FRRTY
  u32 0x48 0 1
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr FRRTHIS
