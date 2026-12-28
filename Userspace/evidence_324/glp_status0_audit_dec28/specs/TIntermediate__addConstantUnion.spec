# fork G, Dec 28: TIntermediate::addConstantUnion(this, constUnion, type, line) stock 0x97b8feb0. Body: pool allocate 0x34 (fast path with the NCPOOL model), copy 9 words of *type (0x4..0x24), store constUnion, call vtable setLine through PTR_vtable (data, fixed). Needs only a readable 0x28 type block. NOT natively run.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type ACTYPE 0x40
  rand 0x4
  rand 0x8
  rand 0xc
  rand 0x10
  rand 0x14
  rand 0x18
  rand 0x1c
  rand 0x20
  rand 0x24
type ACUN 0x20
  randfill 0 0x20 0x40000000
type ACTHIS 0x40
  randfill 0 0x40 0x40000000
func TIntermediate__addConstantUnion
  arg 0 ptr ACTHIS
  arg 1 ptr ACUN
  arg 2 ptr ACTYPE
  arg 3 pick 0 1 7 0x10000
gset SRD_a7b7ba1c &NCTD
