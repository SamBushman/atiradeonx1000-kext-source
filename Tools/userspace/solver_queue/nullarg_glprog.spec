# fork H: arg0 NULL ~50% of trials, other args left to the harness (glprog entry-null-test rows)
type Obj 0x400
  randfill 0x0 0x400 4096
func _mem_CreatePool
  arg 0 ptr Obj 50
func _LookUpSymbol
  arg 0 ptr Obj 50
func _DeleteTokenStream
  arg 0 ptr Obj 50
func TAllocation__checkAllocList
  arg 0 ptr Obj 50
func RemoveSymbol
  arg 0 ptr Obj 50
func RemoveConstantUnion
  arg 0 ptr Obj 50
func DeleteLinker
  arg 0 ptr Obj 50
func DeleteCompiler
  arg 0 ptr Obj 50
func _BlockAddSuccessor
  arg 0 ptr Obj 50
func __ZdlPv
  arg 0 ptr Obj 50
