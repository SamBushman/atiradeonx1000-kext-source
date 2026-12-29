# fork H Dec 29 j531: gld_dtor_v1.spec (a5ee7661) funcs for the 9 non-target rows + G spec_gld_dtor_null_g2 (84d4d858) blocks (arg0 ptr Obj 50) for the 5 deleting dtors
# gld_dtor_v1.spec (fork G, Dec 18): GLDriver shader-compiler destructors; this = a zeroed 0x400-byte object with random small words, arg1 = the in-charge flag (0/1). The stock table addresses of these rows are in __textcoal_nt (not in otool's __text listing).
type Obj 0x400
  randfill 0x0 0x400 4096
func LoopHeader__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopFooter__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopRegister__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopRegister__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedSet__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedSet__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedConstSet__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedInputSet__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedOutputSet__dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopHeader__deleting_dtor
  arg 0 ptr Obj 50
  arg 1 int 0 1
func LoopFooter__deleting_dtor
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
