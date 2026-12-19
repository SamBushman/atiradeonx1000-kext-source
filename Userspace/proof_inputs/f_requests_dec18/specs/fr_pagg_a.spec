# ParseAggregate (stock 97b99398), imp, normal-completion spec a (fork F, Dec 18): arg0 = packed line, arg1 = a TIntermAggregate-like node (vtable: +0x0 getLine -> 1, +0x64 getSequence -> a vector object, +0x38 qualifier getter), arg2 = parse-context node. node op (+0x30) random 0..5 selects the error text (97b994a4..97b994c8, 97b994d0..97b9959c, sprintf/string paths, 97b995c8 -> 97b9980c). malloc forced to zeroed nodes (std::string temporaries). The deeper child-processing path (97b995d4 .. 97b997f8) needs a node whose op is 0x25/!= and a child vector: see fr_pagg_b.
type FRPAVT 0x100
  fnq 0x0 2 1
  fnqp 0x64 0 FRPAVEC
  fnq 0x38 1 0
type FRPAVEC 0x40
  ptr 0x4 FRPAARR
type FRPAARR 0x40
type FRPAN 0x80
  ptr 0x0 FRPAVT
  u32 0x30 0 5
type FRPAMAL 0x400
type FRPACTX 0x100
func ParseAggregate
  arg 0 pick 0x50001 0x50000 0x1
  arg 1 ptr FRPAN
  arg 2 ptr FRPACTX
