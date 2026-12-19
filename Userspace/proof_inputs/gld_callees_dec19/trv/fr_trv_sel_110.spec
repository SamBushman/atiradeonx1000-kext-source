# TIntermSelection__traverse traverse (stock 97b980c0) sel_110 (fork F, Dec 19): preVisit=1 postVisit=1 rightToLeft=0, callback returns 0/1 per trial, children SYMN/CUN/BRN
type TRV 0x40 share
  fnq 0x0 0 0 1
  fnq 0x4 1 0 1
  fnq 0x10 2 0 1
  fnq 0x18 3 0 1
  fnq 0x1c 4 0 1
  set 0x20 0x0
  set 0x24 0x1
  set 0x28 0x1
  set 0x2c 0x0
type SYMVT 0x10 share
  fnaddr 0x8 TIntermSymbol__traverse
type CUVT 0x10 share
  fnaddr 0x8 TIntermConstantUnion__traverse
type BRVT 0x10 share
  fnaddr 0x8 TIntermBranch__traverse
type SYMN 0x40
  ptr 0x0 SYMVT
type CUN 0x40
  ptr 0x0 CUVT
type BRN 0x40
  ptr 0x0 BRVT
  ptr 0xc SYMN 60
type ROOTVT 0x10 share
  fnaddr 0x8 TIntermSelection__traverse
type ROOT 0x40
  ptr 0x0 ROOTVT
  ptr 0x8 CUN 60
  ptr 0xc BRN 60
  ptr 0x10 SYMN 60
  ptr 0x30 SYMN
  ptr 0x34 CUN 60
  ptr 0x38 BRN 60
func TIntermSelection__traverse
  gptr @T TRV 100
  gwatchp @T - 0x20 1
  arg 0 ptr ROOT
  arg 1 ptr TRV
