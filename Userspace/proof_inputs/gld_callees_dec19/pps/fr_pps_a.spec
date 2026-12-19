# PaParseStrings (stock 97badddc) imp row, a (fork F, Dec 19): one empty string, lengths NULL (defaultLength = strlen 0), flag 0: yyparse sees EOF
type PPMAL 0x400
type PPREP 0x400
  set 0x4 0x3f0
type PPSINK 0x10
  ptr 0x0 PPREP 100 +0xc
  set 0x4 0x4
type PPEMP 0x10
  set 0x0 0x00000000
type PPSTRS 0x20
  ptr 0x0 PPEMP
type PPLENS 0x10
type PPSYMT 0x10
type PPPC 0x80
  ptr 0x4 PPSYMT
  ptr 0x8 PPSINK
func PaParseStrings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @X4 _InitPreprocessor
  arg 0 ptr PPSTRS
  arg 1 pick 0
  arg 2 pick 1
  arg 3 pick 0
  arg 4 ptr PPPC
