# variant q (fork F, Dec 19): variant b (InitPreprocessor stubbed 1, first error arm) + empty-rep refcount -3 so the string cleanup 97ba0f54 (_M_destroy call) executes. Forced-arm.
# initializeSymbolTable variant b (fork F, Dec 19): preprocessor-init failure arm (97ba0d50.. de4..e14, f54/f58): FNFUZZ_STUBFN _InitPreprocessor (97b88598 / head 11460) returns 1, so the 'Unable to intialize the Preprocessor' message path runs with the real info sink; the prefix switch index is a constant (see README) so only one of its arms executes.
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
