# ParseSymbol::ResolveOpenGLType (stock 97bba5a8): normal-completion spec e (fork F, Dec 18): this+0xc = type object whose virtuals are recording callbacks: +0x20 basic type = 6, +0x2c size = 1, +0x34 (matrix flag) = 0, +0x38 = 0 (so the early-out is not taken). The function stores the GL type into the halfword at this+0x2c.
type FRRVT 0x100
  fnq 0x20 0 6
  fnq 0x2c 1 1
  fnq 0x34 2 0
  fnq 0x38 3 0
type FRRTY 0x40
  ptr 0x0 FRRVT
type FRRTHIS 0x80
  ptr 0xc FRRTY
  set 0x48 0
func ParseSymbol__ResolveOpenGLType
  arg 0 ptr FRRTHIS
