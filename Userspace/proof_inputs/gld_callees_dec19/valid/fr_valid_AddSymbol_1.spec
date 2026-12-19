# _AddSymbol (stock 97b8a1d8) valid-graph spec 1 (fork F, Dec 19, gen_valid.py): loc -> 8-byte SourceLoc, scope = factory scope (or 0 -> _CurrentScope after _PushScope), atom, kind; empty tree root so no atom-table reads (second insertion needs the global atable: not modelled)
# variant pushed: the argument objects are built by the image's own constructors via gcall
type VLOC 0x10
  set 0x0 0x1
func _AddSymbol
  gcall @POOL _mem_CreatePool 0 0
  gcall @A1 _NewScopeInPool @POOL
  gcall @PS _PushScope @A1
  arg 0 ptr VLOC
  arg 1 pick 0 0
  arg 2 pick 5 77 1000
  arg 3 pick 0 1 2
  gwatchp @A1 - 0x14 1
