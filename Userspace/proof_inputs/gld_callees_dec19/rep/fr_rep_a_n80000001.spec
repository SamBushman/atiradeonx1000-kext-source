# _RepifyConstantLoopSimple (stock 0x97c10548) a_n80000001 (fork F, Dec 19): empty body, count 0x80000001
type RPEND 0x40 share
type RPREG 0x40
  set 0x8 0x40
type RPLB 0x10 share
  set 0x0 0x0
type RPLC 0x10 share
  set 0x0 0x0
type RPCC 0x40 share
  ptr 0x4 RPREG
  ptr 0x10 RPLB
  ptr 0x2c RPLC
  ptr 0x20 RPLOPS
type RPLOPS 0x10 share
  ptr 0x0 RPLAB
type RPLAB 0x20 share


type RPLS 0x40 share
  ptr 0x8 RPEND
  set 0x1c 0x0
  set 0x20 0x0000beef
func _RepifyConstantLoopSimple
  gptr @CL RPLC 100
  gptr @CB RPLB 100
  gptr @LS RPLS 100
  gwatchp @CL 0 0xc 4
  gwatchp @CB 0 0xc 4
  gwatchp @LS - 0x1c 1
  gwatchp @LS - 0x20 1
  arg 0 ptr RPCC
  arg 1 ptr RPLS
  arg 2 ptr RPEND
  arg 3 pick 0x80000001
