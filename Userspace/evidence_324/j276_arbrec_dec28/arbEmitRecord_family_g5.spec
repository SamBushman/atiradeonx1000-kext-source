# arbEmitRecord{1,2,3}Src_op* family spec (fork G, Dec 28): record emitters write one 16-byte record at ctx+0x3c8 array[count]; grow path when capacity (ctx+0x3e0) < count+1 (calloc, memcpy if old bytes, free). Select/negate/mask arguments are 4-word arrays.
type RARR 0x600
type RW4 0x10
  rand 0
  rand 4
  rand 8
  rand 12
type RSEL 0x10
  pick 0 0 1 2 3 4 5 6 7
  pick 4 0 1 2 3 4 5 6 7
  pick 8 0 1 2 3 4 5 6 7
  pick 12 0 1 2 3 4 5 6 7
type RNEG 0x10
  pick 0 0 1
  pick 4 0 1
  pick 8 0 1
  pick 12 0 1
type RCTXA 0x800
  ptr 0x3c8 RARR
  pick 0x3cc 0 1 2 3
  set 0x3e0 0x40
type RCTXB 0x800
  ptr 0x3c8 RARR
  set 0x3cc 5
  set 0x3e0 4
type RCTXC 0x800
  set 0x3cc 0
  set 0x3e0 0
func arbEmitRecord3Src_op44
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op44
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op44
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord2Src_op01
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op01
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op01
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord1Src_op02
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op02
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op02
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord2Src_op02
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op02
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op02
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op03
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op03
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op03
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord3Src_op04
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op04
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op04
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0b
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0b
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0b
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0c
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0c
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord3Src_op0c
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
  arg 12 pick 0 1 2 5 0x12
  arg 13 pick 0 3 0x100
  arg 14 ptr RSEL
  arg 15 ptr RNEG
func arbEmitRecord2Src_op08
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op08
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op08
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op07
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op07
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op07
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op0a
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op0a
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op0a
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op09
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op09
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op09
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord1Src_op0e
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op0e
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op0e
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op47
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op47
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op47
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op49
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op49
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op49
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op4b
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op4b
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op4b
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op43
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op43
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord1Src_op43
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
func arbEmitRecord2Src_op45
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op45
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op45
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op4f
  arg 0 ptr RCTXA
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op4f
  arg 0 ptr RCTXB
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
func arbEmitRecord2Src_op4f
  arg 0 ptr RCTXC
  arg 1 pick 0 1 2 5 0x12 0x13
  arg 2 pick 0 1 7 0x100
  arg 3 ptr RW4
  arg 4 pick 0 1 2 5 0x12
  arg 5 pick 0 3 0x100
  arg 6 ptr RSEL
  arg 7 ptr RNEG
  arg 8 pick 0 1 2 5 0x12
  arg 9 pick 0 3 0x100
  arg 10 ptr RSEL
  arg 11 ptr RNEG
