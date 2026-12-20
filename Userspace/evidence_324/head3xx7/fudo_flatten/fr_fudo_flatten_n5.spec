# FudoPs__vslot69_shouldFlattenIf, 5 instruction node(s) per arm block. Stubs (run script): IfHeader__armsAreSimple:1, Program__hasKillTexture:0.
# Block dlist head at +0x90, first node +0x98 (list +8), sentinel +0x9c (= list+0xc): chain ends at the (shared) block sentinel.
type THIS 0x100
  randfill 0 0x100 64
type NA5 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 BLKA 100 0x9c
type NA4 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NA5 100
type NA3 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NA4 100
type NA2 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NA3 100
type NA1 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NA2 100
type BLKA 0xc0 share
  ptr 0x98 NA1 100
type NB5 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 BLKB 100 0x9c
type NB4 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NB5 100
type NB3 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NB4 100
type NB2 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NB3 100
type NB1 0x40
  ptr 0 VT 100
  pick 0x14 0 1 1
  ptr 8 NB2 100
type BLKB 0xc0 share
  ptr 0x98 NB1 100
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
