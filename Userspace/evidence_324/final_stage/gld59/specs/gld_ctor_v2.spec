# gld_ctor_v2.spec (fork G, Dec 18): constructors of the GLDriver shader-compiler classes, run with their direct callees stubbed identically in both images (FNFUZZ_STUBFN, tools gld_callee_stubs.py):
# the function's own stores (vtable word, field copies, flag bits) are compared; the callees are separate paired functions. Arguments are zero-filled 0x400-byte objects with random small words.
type Obj 0x400
  randfill 0x0 0x400 4096
func LoopFooter__ctor_eadd0
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopFooter__ctor_eae98
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopHeader__ctor_eaee8
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopHeader__ctor_eafe4
  arg 0 ptr Obj
  arg 1 ptr Obj
func LaneInfo__ctor_10e7b8
  arg 0 ptr Obj
  arg 1 ptr Obj
func LaneInfo__ctor_10e814
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopRegister__ctor_125fe8
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopRegister__ctor_126034
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedOutputSet__ctor_126080
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedConstSet__ctor_1264c4
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedConstSet__ctor_126538
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedInputSet__ctor_1265ac
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedInputSet__ctor_126620
  arg 0 ptr Obj
  arg 1 ptr Obj
func LoopIndexedOutputSet__ctor_126694
  arg 0 ptr Obj
  arg 1 ptr Obj
