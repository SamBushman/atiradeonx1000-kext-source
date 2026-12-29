# spec_gld_dtor_null_g1 (G, Dec 29): NULL-this and valid-this variants of the 5 deleting dtors (same type as gld_dtor_v1.spec a5ee7661).
# Each function appears twice: the harness picks one func block per trial, so ~50% of the trials pass this==NULL (the beqlr-taken / this==NULL block).
type Obj 0x400
  randfill 0x0 0x400 4096
func LoopHeader__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopHeader__deleting_dtor
  arg 0 int 0
  arg 1 int 0 1
func LoopFooter__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopFooter__deleting_dtor
  arg 0 int 0
  arg 1 int 0 1
func LoopIndexedConstSet__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedConstSet__deleting_dtor
  arg 0 int 0
  arg 1 int 0 1
func LoopIndexedInputSet__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedInputSet__deleting_dtor
  arg 0 int 0
  arg 1 int 0 1
func LoopIndexedOutputSet__deleting_dtor
  arg 0 ptr Obj
  arg 1 int 0 1
func LoopIndexedOutputSet__deleting_dtor
  arg 0 int 0
  arg 1 int 0 1
