# gld_nullthis_v1.spec (fork G, Dec 18): the 7 deleting dtors with this==NULL 50% of the trials (needs FNFUZZ_MAPZERO: the vtable stores precede the NULL test).
type Obj 0x400
  randfill 0x0 0x400 4096
func LoopHeader__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopFooter__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopRegister__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopIndexedSet__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopIndexedConstSet__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopIndexedInputSet__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopIndexedOutputSet__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
