# ParseAggregate spec b: node op 0x25 (skips the error text, 97b995a0) with an EMPTY sequence vector (begin == end): 97b995c0 falls to 97b995c8 (ctx+0x74 = 1) and returns.
type FRPAVT 0x100
  fnq 0x0 2 1
  fnqp 0x64 0 FRPAVEC
type FRPAVEC 0x40
  ptr 0x4 FRPAARR
  ptr 0x8 FRPAARR
type FRPAARR 0x40 share
type FRPAN 0x80
  ptr 0x0 FRPAVT
  set 0x30 0x25
type FRPAMAL 0x400
type FRPACTX 0x100
func ParseAggregate
  arg 0 pick 0x50001
  arg 1 ptr FRPAN
  arg 2 ptr FRPACTX
