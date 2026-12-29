# spec_gld_dtor_null_g2 (G, Dec 29): nullarg_glprog.spec form (arg 0 ptr Obj 50 => this==NULL in ~50% of the trials), one block per deleting dtor; use with ledger pc 'ii' (pc 'p' made the harness substitute the arena for arg0 = 0)
type Obj 0x400
  randfill 0x0 0x400 4096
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
