# FAMILY spec: GLDriver Inst__* (111 open rows), fork F Dec 20 (gen_gld_ir.py). Object model in the generator docstring. NOT G5-run; emulator-measured per member in fam_gld_Inst.measure.tsv.
type FM_ARENA 0x4000 share
  self 0x8 0x100
  self 0x10 0x3f00
type FM_OPCT 0x400 share
  pick 0x0 0 4
  pick 0x38 0 4
  pick 0x70 0 4
  pick 0xa8 0 4
  pick 0xe0 0 4
type FM_TVT 0x400 share
  fnqp 0x16c 3 FM_OPCT
type FM_TARGET 0x80 share
  ptr 0x0 FM_TVT
  pick 0x2c 1 100
type FM_PROG 0x4000 share
  ptr 0x8 FM_COMP
  ptr 0x384 FM_BLKA
  ptr 0x388 FM_BLKB
  ptr 0x394 FM_PDATA 50
  ptr 0x398 FM_PDATA 50
  ptr 0x3bc FM_BITSET
  pick 0xa8 0 1 100
  set 0x3a0 0
  pick 0x3ac 0
type FM_COMP 0x800 share
  ptr 0x3f0 FM_PSET
  ptr 0x3f4 FM_PSET
  ptr 0x3e0 FM_HTAB
  ptr 0x3e4 FM_HTAB
  ptr 0x3e8 FM_HTAB
  ptr 0x3d8 FM_VECT
  ptr 0x30c FM_TARGET
  ptr 0x374 FM_ARENA
  ptr 0x378 FM_ARENA
  ptr 0x6c4 FM_PROG
  pick 0x658 5 100
type FM_OPINFO 0x40 share
  pick 0x8 0 1 2 0x31 0xfb 0x1f
  ptr 0xc FM_COMP
type FM_VT 0x400 share
  fnq 0x14 1 1 2 3
  fnq 0x40 4 0 1
  fnq 0x50 2 0 1
  fnq 0x74 3 0 1
  fnq 0x0 2 0 1
  fnq 0x4 2 0 1
  fnq 0x8 2 0 1
  fnq 0xc 2 0 1
  fnq 0x10 2 0 1
  fnq 0x18 2 0 1
  fnq 0x1c 2 0 1
  fnq 0x20 2 0 1
  fnq 0x24 2 0 1
  fnq 0x28 2 0 1
  fnq 0x2c 2 0 1
  fnq 0x30 2 0 1
  fnq 0x34 2 0 1
  fnq 0x38 2 0 1
  fnq 0x3c 2 0 1
  fnq 0x44 2 0 1
  fnq 0x48 2 0 1
  fnq 0x4c 2 0 1
  fnq 0x54 2 0 1
  fnq 0x58 2 0 1
  fnq 0x5c 2 0 1
  fnq 0x60 2 0 1
  fnq 0x64 2 0 1
  fnq 0x68 2 0 1
  fnq 0x6c 2 0 1
  fnq 0x70 2 0 1
  fnq 0x78 2 0 1
  fnq 0x7c 2 0 1
  fnq 0x80 2 0 1
  fnq 0x84 2 0 1
  fnq 0x88 2 0 1
  fnq 0x8c 2 0 1
  fnq 0x90 2 0 1
  fnq 0x94 2 0 1
  fnq 0x98 2 0 1
  fnq 0x9c 2 0 1
  fnq 0xa0 2 0 1
  fnq 0xa4 2 0 1
  fnq 0xa8 2 0 1
  fnq 0xac 2 0 1
  fnq 0xb0 2 0 1
  fnq 0xb4 2 0 1
  fnq 0xb8 2 0 1
  fnq 0xbc 2 0 1
  fnq 0xc0 2 0 1
  fnq 0xc4 2 0 1
  fnq 0xc8 2 0 1
  fnq 0xcc 2 0 1
  fnq 0xd0 2 0 1
  fnq 0xd4 2 0 1
  fnq 0xd8 2 0 1
  fnq 0xdc 2 0 1
  fnq 0xe0 2 0 1
  fnq 0xe4 2 0 1
  fnq 0xe8 2 0 1
  fnq 0xec 2 0 1
  fnq 0xf0 2 0 1
  fnq 0xf4 2 0 1
  fnq 0xf8 2 0 1
  fnq 0xfc 2 0 1
  fnq 0x100 2 0 1
  fnq 0x104 2 0 1
  fnq 0x108 2 0 1
  fnq 0x10c 2 0 1
  fnq 0x110 2 0 1
  fnq 0x114 2 0 1
  fnq 0x118 2 0 1
  fnq 0x11c 2 0 1
  fnq 0x120 2 0 1
  fnq 0x124 2 0 1
  fnq 0x128 2 0 1
  fnq 0x12c 2 0 1
  fnq 0x130 2 0 1
  fnq 0x134 2 0 1
  fnq 0x138 2 0 1
  fnq 0x13c 2 0 1
  fnq 0x140 2 0 1
  fnq 0x144 2 0 1
  fnq 0x148 2 0 1
  fnq 0x14c 2 0 1
  fnq 0x150 2 0 1
  fnq 0x154 2 0 1
  fnq 0x158 2 0 1
  fnq 0x15c 2 0 1
  fnq 0x160 2 0 1
  fnq 0x164 2 0 1
  fnq 0x168 2 0 1
  fnq 0x16c 2 0 1
  fnq 0x170 2 0 1
  fnq 0x174 2 0 1
  fnq 0x178 2 0 1
  fnq 0x17c 2 0 1
  fnq 0x180 2 0 1
  fnq 0x184 2 0 1
  fnq 0x188 2 0 1
  fnq 0x18c 2 0 1
  fnq 0x190 2 0 1
  fnq 0x194 2 0 1
  fnq 0x198 2 0 1
  fnq 0x19c 2 0 1
  fnq 0x1a0 2 0 1
  fnq 0x1a4 2 0 1
  fnq 0x1a8 2 0 1
  fnq 0x1ac 2 0 1
  fnq 0x1b0 2 0 1
  fnq 0x1b4 2 0 1
  fnq 0x1b8 2 0 1
  fnq 0x1bc 2 0 1
  fnq 0x1c0 2 0 1
  fnq 0x1c4 2 0 1
  fnq 0x1c8 2 0 1
  fnq 0x1cc 2 0 1
  fnq 0x1d0 2 0 1
  fnq 0x1d4 2 0 1
  fnq 0x1d8 2 0 1
  fnq 0x1dc 2 0 1
  fnq 0x1e0 2 0 1
  fnq 0x1e4 2 0 1
  fnq 0x1e8 2 0 1
  fnq 0x1ec 2 0 1
  fnq 0x1f0 2 0 1
  fnq 0x1f4 2 0 1
  fnq 0x1f8 2 0 1
  fnq 0x1fc 2 0 1
type FM_BUF 0x40
  objfill 0 0x40
type FM_VEC 0x40
  set 0x0 4
  set 0x4 2
  ptr 0x8 FM_VDATA
type FM_VDATA 0x40
  ptr 0x0 FM_LEAF0
  ptr 0x4 FM_LEAF0
type FM_VREG 0x200
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_LEAF0 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  set 0x14 0
type FM_LEAF 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG 50
  set 0x14 0
type FM_VKEY 0x240
  ptr 0xb0 FM_IRIL
  ptr 0x238 FM_COMP
  pick 0x224 0 0x01010101
  pick 0x228 0 0x01010101 0x01000000
  pick 0x22c 0 0x01010101
  pick 0x230 0 0x01010101
  pick 0xa0 0 1 4
  pick 0xa4 0 1 4
  set 0x170 0xffffffff
  pick 0x168 0 1 2 0xffffffff
  pick 0x16c 0 1 2 0xffffffff
  pick 0x174 0 1 2 0xffffffff
  pick 0x178 0 1 2 0xffffffff
  pick 0x17c 0 1 2 0xffffffff
  pick 0x180 0 1 2 0xffffffff
  pick 0x184 0 1 2 0xffffffff
  pick 0x188 0 1 2 0xffffffff
  pick 0x18c 0 1 2 0xffffffff
  pick 0x190 0 1 2 0xffffffff
  pick 0x194 0 1 2 0xffffffff
  pick 0x198 0 1 2 0xffffffff
  pick 0x19c 0 1 2 0xffffffff
  pick 0x1a0 0 1 2 0xffffffff
  pick 0x1a4 0 1 2 0xffffffff
  u32 0x20 0 3
  u32 0x24 0 3
  u32 0x28 0 3
  u32 0x2c 0 3
type FM_BLKB 0x400
  ptr 0x0 FM_VT
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_BLKA 0x400
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_VECT 0x20
  set 0x0 0x20
  set 0x4 0
  ptr 0x8 FM_VDAT
type FM_VDAT 0x100
type FM_PSET 0x400
type FM_HTAB 0x40
  set 0x0 1
  ptr 0x8 FM_BKTS
  fnq 0xc 2 0 1
  fnq 0x10 3 0 1
type FM_BKTS 0x10
  ptr 0x0 FM_BKT 60
type FM_BKT 0x20
  set 0x0 4
  u32 0x4 0 2
  ptr 0x8 FM_VDAT
type FM_DLN 0x40
type FM_PDATA 0x100
type FM_BITSET 0x100
  u32 0x0 1 3
  u32 0x4 0 40
type FM_BLOCK 0x400 share
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77

type FM_VREG0 0x200
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF0
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_IRIL 0x1c0
  ptr 0x0 FM_VT
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG0
  ptr 0x90 FM_LEAF0 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG0
  ptr 0xa8 FM_LEAF0 70
  ptr 0xbc FM_VREG0
  ptr 0xc0 FM_LEAF0 70
  ptr 0xd4 FM_VREG0
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77

type R1x0_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x11 0x12 0x13
type R1x0_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R1x0_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R2x2_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x11 0x12 0x13
type R2x2_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R2x2_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R3x4_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x1b 0x1c 0x1d
type R3x4_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R3x4_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R4x6_R4x6_G6 0x100
  set 0x0 0
  pick 0x4 0x0 0x1 0xffffffff
type R4x6_FM_BLOCK 0x400
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
  ptr 0x4 R4x6_R4x6_G6
type R4x6_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 R4x6_FM_BLOCK
  set 0x14c 0x77
type R5x9_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x12 0x13 0x14
type R5x9_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R5x9_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R6x11_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x11 0x12 0x13
type R6x11_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R6x11_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R7x13_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x28 0x29 0x2a
type R7x13_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R7x13_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R8x15_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x12 0x13 0x14
type R8x15_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R8x15_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
type R9x17_FM_OPINFO 0x40
  ptr 0xc FM_COMP
  pick 0x8 0x0 0x11 0x12 0x13
type R9x17_FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 R9x17_FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77
func Inst__isBeforeOrSame
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr R4x6_FM_IRI
func Inst__nearestCommonAncestorBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__rewriteClampPattern_001398b4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R7x13_FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_PROG
func Inst__swizzleThroughProducer_0013d820
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__mergeIntoPartner_0013f3d4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__isPlainSingleUse
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__noIfHeaderBetweenBlocks
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__noBarrierBetween
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__allUsesCounted
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__findDeepestChain
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRI
  arg 5 ptr FM_IRIL
func Inst__opcodeOrSourcesDiffer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__sameOpcodeAndSources
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__sameOrEquivalentSource
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__sourcesRelated
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__canFuseAddMul
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R1x0_FM_IRI
  arg 1 ptr FM_PROG
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__constantLanesAllowFusion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
func Inst__hoistToOperandBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__deleteMergedSources
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_IRIL
func Inst__foldOutputScaleChain
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__trySwapOperandSources
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
  arg 6 ptr FM_IRIL
func Inst__foldOutputScaleIntoConstants
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_COMP
func Inst__forwardSelectToProducer_0014846c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__forwardSelectToProducer_001486e8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__cloneSplatProducer_00148980
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__mergeLaneProducers_00148d8c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__foldChainedDest_001494dc
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
  arg 2 ptr FM_IRI
func Inst__tryComposeSelectWithProducer_00149de4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_COMP
func Inst__extraSelectCoversDest
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__swizzleTextureFetchOutput
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_PROG
func Inst__tryCopyPropagate
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__collapseMulSplatByDotOnes
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseAddIntoMadMulAddend
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R2x2_FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseAddOfMulToMad
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__collapseMulOfAddWithUnitConstant
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__combineOperandSelects
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3
  arg 3 ptr FM_IRIL
  arg 4 pick 0 1 2 3
func Inst__matchOperandPairs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
  arg 5 ptr FM_IRIL
func Inst__mergeSelectsFrom
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__collapseMadOfMulToDot2Add
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseMadWithDot2AddToDot3
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseDot3VectorTimesScaledVector
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R3x4_FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseThreeComponentSumToDot3
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__replaceDuplicateInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
func Inst__reassociate_14e6e4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R5x9_FM_IRI
  arg 1 ptr FM_PROG
func Inst__swapSharedTermBetweenUses
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__swapMatchedOperandsBetweenUses
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__reassociateUsePair
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__findReassociatePair
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__reassociate_150b94
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R6x11_FM_IRI
  arg 1 ptr FM_IRI
func Inst__collapseAddOfScaledMov
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__sourceOneMatchesConstant
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
func Inst__mergeSplatSourceInsts_00151370
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__mergeSplatSourceInsts_00151a74
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__mergeSplatSourceInsts_001524b8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__mergeAddWithSharedConstant_00152ea8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_PROG
func Inst__mergeMulWithSharedConstant_001541f0
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
func Inst__mergeComponentMovsIntoCnd
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__threeSourcesAreRegisters_0015546c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__mergeMinMaxWithSource_00155654
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
func Inst__collapseAlgebraic_00155a60
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__destSelectsCompatible
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
func Inst__collapseAssociativeChain_00156d48
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__distributeSplatOperand_00157b78
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
func Inst__canShiftTargetField
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 ptr FM_PROG
func Inst__collapseAlgebraic_00158264
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_PROG
func Inst__shiftTargetField
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 ptr FM_IRIL
func Inst__shiftTargetFieldFromProducer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_PROG
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__distributeResultScale
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__foldCndWithConstantCondition
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__normalizeCompareOpcode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Inst__foldCompareChain_00159b58
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Inst__takeOutCommonFactor
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__foldMovIntoProducer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__skipSplatChain
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
func Inst__matchScaledSource
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
func Inst__mergeAddAndMadSharedOperands
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__collapseAlgebraic_0015c6d4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseAlgebraic_0015ceb0
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__collapseMulOfExps
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseClampToSaturate
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__tryMix
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
func Inst__insertMovForExtraSource_0015f44c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
func Inst__foldProducerIntoConsumer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
func Inst__foldPowOfConstant
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_PROG
func Inst__mergeSplatSourceInsts_00161748
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
func Inst__mergeSplatSourceInsts_001621c8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
func Inst__collapseIntoExtraSourceDispatch
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__collapseWithChainedSource
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Inst__tryCollapseSimilar
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
  arg 6 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__hoistScalarMulOutOfDot
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_PROG
func Inst__mergeMovAndMadByLanes
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__rewriteSourceSelects_00165788
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__insertMovForOperand
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_COMP
func Inst__writtenLanesAllMatchValue
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Inst__allWrittenLanesSatisfy
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Inst__findLaneProducer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_COMP
func Inst__isFoldableSingleUse
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_BLOCK
  arg 2 ptr FM_PROG
func Inst__compareScheduleSlack
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__isMulDotWithinLimits
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Inst__splitAndMerge
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R8x15_FM_IRI
  arg 1 ptr FM_PROG
func Inst__tryDp3Add
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr R9x17_FM_IRI
  arg 1 ptr FM_PROG
  arg 2 ptr FM_COMP
func Inst__foldProducerIntoOperand
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
  arg 5 ptr FM_PROG
  arg 6 pick 0 1 2 3 4 0x31 0xffffffff
  arg 7 pick 0 1 2 3 4 0x31 0xffffffff
  arg 8 ptr FM_IRIL
  arg 9 ptr FM_IRIL
func Inst__mergeSourceInstructions
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_COMP
func Inst__foldSourceProducerIntoConsumer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
  arg 2 ptr FM_IRI
  arg 3 ptr FM_PROG
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
  arg 6 ptr FM_IRIL
func Inst__r300ReassociateAddPair
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRIL
  arg 3 ptr FM_PROG
func Inst__foldSelectIntoUsers
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__r300Peephole_1882a4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_COMP
func Inst__movAndShiftUseVector
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_PROG
func Inst__sourceIsConstantRegisterNotKind3
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3
func Inst__computeKey
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
func Inst__compareForMerge
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 ptr FM_IRI
func Inst__rewriteSetOpcodesWithLiterals
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_IRI
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_PROG
