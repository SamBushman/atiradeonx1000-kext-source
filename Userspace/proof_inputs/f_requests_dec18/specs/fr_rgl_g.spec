# ParseSymbol::ResolveOpenGLType: random-combination normal-completion spec (fork F, Dec 18): every virtual is a recording callback returning one of several values per call (basic type 0..14, size 1..5, matrix flag 0/1, +0x38 0/1) and this+0x48 random 0/1, to sweep the whole jump-table/size grid (100 trials). Complements the deterministic fr_rgl_a..f.
type FRRVT 0x100
  fnq 0x20 0 1 2 3 4 5 6 7 8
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
