# TParseContext::arrayErrorCheck (stock 97b9c180) imp row, w (fork F, Dec 19): FORCED-ARM: map insert_unique stubbed (97c30be0=c2580) to report inserted=false -> the INTERNAL ERROR inserting new symbol arm (unreachable naturally: find just missed the key); labelled forced-arm (stock-side STUBFN of a callee, same for sc/rot)
type AEMAL 0x400
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type AEREP 0x40
  set 0x0 0x3
  set 0x4 0x3
  set 0x8 0x0
  set 0xc 0x61626300
type AETXT 0x10
  ptr 0x4 AEREP 100 +0xc
type AERRREP 0x400
  set 0x4 0x3f0
type AESINK 0x10
  ptr 0x0 AERRREP 100 +0xc
  set 0x4 0x4
type AEPC 0x40
  ptr 0x4 AESYMT
  ptr 0x8 AESINK
type AEINT 0x10
  set 0x0 4
type AEUN 0x100
  fnq 0x40 2 2
type AEUNOBJ 0x80
  ptr 0x0 AEUN
  ptr 0x30 AEINT
type AENODEV 0x100
  fnqp 0x18 1 AEUNOBJ
type AENODE 0x10
  ptr 0x0 AENODEV
type AEH 0x20 share
  ptr 0x8 AEH
  ptr 0xc AEH
type AELV 0x20
  ptr 0x0 NCPOOL
  ptr 0x4 AEH
type AEARR 0x10 share
  ptr 0x0 AELV
type AESYMT 0x10
  ptr 0x0 AEARR
  ptr 0x4 AEARR 100 +0x4
func TParseContext__arrayErrorCheck
  arg 0 ptr AEPC
  arg 1 pick 0x50000
  arg 2 ptr AETXT
  arg 3 pick 3
  arg 4 pick 0
  arg 5 pick 1
  arg 6 pick 0
  arg 7 pick 0
  arg 8 pick 0
  arg 9 pick 0
  arg 10 ptr AENODE
gset SRD_a7b7ba1c &NCTD
