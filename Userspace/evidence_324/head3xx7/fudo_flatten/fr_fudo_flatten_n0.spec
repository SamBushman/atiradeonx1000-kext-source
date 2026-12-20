# FudoPs__vslot69_shouldFlattenIf, 0 instruction node(s) per arm block. Stubs (run script): IfHeader__armsAreSimple:1, Program__hasKillTexture:0.
# Block dlist head at +0x90, first node +0x98 (list +8), sentinel +0x9c (= list+0xc): chain ends at the (shared) block sentinel.
type THIS 0x100
  randfill 0 0x100 64
type BLKA 0xc0 share
  self 0x98 0x9c
type BLKB 0xc0 share
  self 0x98 0x9c
type VT 0x80
  fnq 0x28 0 0 1 1
type IF 0x140
  pick 0xc 0 0x800
  ptr 0x134 BLKA 100
  ptr 0x138 BLKB 100
type OPT 0x700
  pick 0x64c 3 0 1 1 1
func FudoPs__vslot69_shouldFlattenIf
  arg 0 ptr THIS
  arg 1 ptr IF
  arg 2 ptr OPT
