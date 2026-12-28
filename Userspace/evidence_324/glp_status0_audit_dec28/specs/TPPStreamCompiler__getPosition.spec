# fork G, Dec 28: TPPStreamCompiler::getPosition(this) stock 0x97bc3dfc. Path: pool allocate 0x28 (NCPOOL model), operator_new + ParseOperand/ParseSymbol ctors (imports, real), SetName(_compileUtilString), SetParseTreeType, ParseSymbolTable::processOperand(*(this+0x68), operand). Model: this+0x68 -> empty ParseSymbolTable (first +0, last +4, buckets +8 -> one empty bucket, bucket count +0x10 = 1). UNVERIFIED: FindSymbol/InsertSymbol field use beyond +0x10 not traced; confirm stock-normal >= 20 in a first run before trusting. NOT natively run.
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
type PSBUCK 0x10
type PSLIM 0x20
  set 0x4 0
  set 0x10 0
  set 0x18 0
  set 0x1c 0
type PST 0x80
  set 0x0 0
  set 0x4 0
  ptr 0x8 PSBUCK
  ptr 0xc PSLIM
  set 0x10 1
type GPTHIS 0x80
  ptr 0x68 PST
func TPPStreamCompiler__getPosition
  arg 0 ptr GPTHIS
gset SRD_a7b7ba1c &NCTD
