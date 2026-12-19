# initializeSymbolTable variant p (fork F, Dec 19): forced-arm for the string/pragma/extension cleanup blocks 97ba0f50,0f54,0f64,0f74,0fa0,0fb0,1030,1044,1054. The TParseContext is the stack object at r1+0x40 (r7 of the PaParseStrings call): its pragma map count is at +0x50 (0x90(r1)), extension map count at +0x38 (0x78(r1)), the pool string at +0x58. Row env STUBFN=97badddc=3dc60:V/r7+0x38=0x00000001/r7+0x50=0x00000001 stubs PaParseStrings (V=0 normal path, V=1 second error arm) and writes both counts = 1 through r7 (register-relative, frame independent); the erase blocks then run on the valid empty header trees (parent 0). gset SRD_ERC = _S_empty_rep refcount word = -3: the string at +0x58 starts as the empty rep, so its refcount decrement sees old <= 0 and calls _M_destroy (pool allocator: no-op). Labelled forced-arm (callee stubbed, counts written, empty-rep refcount set).
# initializeSymbolTable direct call on live state (fork F, Dec 18). Bootstrap = _ShInitialize WITHOUT generateBuiltInSymbolTable: InitProcess; operator_new(0x34) + TPoolAllocator(1,0x2000,0x10) + push + SetGlobalPoolAllocatorPtr (the same steps _ShInitialize does when _PerProcessGPA==0), so no bootstrap step executes initializeSymbolTable. TBuiltIns getters are stateless (static strings, arg0 unused); language 0/1 = the two real calls generateBuiltInSymbolTable makes; arg3 = TBuiltInResource with the GetResources() values; arg2 = info sink (written only on error paths); arg4 (symbolTable) unused by the function (GetSymbolTable(language) is internal).
type ISTBI 0x40
type ISTRES 0x40
  set 0x0 0x8
  set 0x4 0x6
  set 0x8 0x8
  set 0xc 0x8
  set 0x10 0x10
  set 0x14 0x200
  set 0x18 0x20
  set 0x1c 0x0
  set 0x20 0x10
  set 0x24 0x10
  set 0x28 0x200
  set 0x2c 0x4
type ISTREP 0x400
  set 0x4 0x3f0
type ISTSINK 0x10
  ptr 0x0 ISTREP 100 +0xc
  set 0x4 0x4
func initializeSymbolTable
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  arg 0 ptr ISTBI
  arg 1 pick 0 1
  arg 2 ptr ISTSINK
  arg 3 ptr ISTRES
  arg 4 pick 0
gset SRD_ERC 0xfffffffd
