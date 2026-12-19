# TIntermediate::parseConstTree (stock 97b9a170) c (fork F, Dec 19): root = TIntermConstantUnion (real traverse): ParseConstantUnion callback, no error -> returns 0 (97b9a300)
type PCRREP 0x400
  set 0x4 0x3f0
type PCSINK 0x10
  ptr 0x0 PCRREP 100 +0xc
  set 0x4 0x4
type PCOBJ 0x40
  ptr 0x0 PCSINK
type PCARR 0x100
type PCTYPE 0x40
  set 0x24 0x0
  set 0x8 0x0
  set 0x1c 0x0
type PCVT 0x40 share
  fnq 0x0 6 0x10000
  fnaddr 0x8 TIntermConstantUnion__traverse
type PCROOT 0x80
  ptr 0x0 PCVT
func TIntermediate__parseConstTree
  arg 0 ptr PCOBJ
  arg 1 pick 5
  arg 2 ptr PCROOT
  arg 3 ptr PCARR
  arg 4 ptr PCARR
  arg 5 ptr PCOBJ
  arg 6 ptr PCTYPE
  arg 7 pick 0
