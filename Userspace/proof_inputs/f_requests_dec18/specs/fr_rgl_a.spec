# ParseSymbol::ResolveOpenGLType (stock 97bba5a8): normal-completion spec a (fork F, Dec 18): this+0xc = type object whose virtuals are recording callbacks: +0x20 basic type = 1, +0x2c size = 2, +0x34 (matrix flag) = 1, +0x38 = 0 (so the early-out is not taken). The function stores the GL type into the halfword at this+0x2c.
type FRRVT 0x100
  fnq 0x20 0 1
  fnq 0x2c 1 2
  fnq 0x34 2 1
  fnq 0x38 3 0
type FRRTY 0x40
  ptr 0x0 FRRVT
type FRRTHIS 0x80
  ptr 0xc FRRTY
  set 0x48 0
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr FRRTHIS
