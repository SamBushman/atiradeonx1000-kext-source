# fork G, Dec 28: TPPStreamCompiler::newTemporary(this, type) stock 0x97bc41b0. As getPosition plus TemporaryAllocator::getTemporary(*(this+0x60), glType from the symbol), GetGLStringForType, sprintf. this+0x60 -> TemporaryAllocator: layout not traced here (getTemporary reads slot arrays; with a zeroed 0x40 object it returns a value or 0 on unknown glType) -> model as zero block. UNVERIFIED, same caveat as getPosition. NOT natively run.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type PSBUCK 0x10
type PST 0x40
  set 0x0 0
  set 0x4 0
  ptr 0x8 PSBUCK
  set 0xc 0
  set 0x10 1
type TEMPAL 0x40
type NTTYPE 0x40
  rand 0x4
  rand 0x8
  rand 0xc
  rand 0x10
  rand 0x14
  rand 0x18
  rand 0x1c
  rand 0x20
  rand 0x24
type NTTHIS 0x80
  ptr 0x60 TEMPAL
  ptr 0x68 PST
func TPPStreamCompiler__newTemporary
  arg 0 ptr NTTHIS
  arg 1 ptr NTTYPE
gset SRD_a7b7ba1c &NCTD
