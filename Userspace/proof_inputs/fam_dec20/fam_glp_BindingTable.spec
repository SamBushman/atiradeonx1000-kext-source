# FAMILY spec: libGLProgrammability BindingTable__* (21 open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = TPPStreamCompiler built by the compileNode bootstrap. NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).
type GP_NODE 0x200
  objfill 0 0x200
func BindingTable__InsertAttribRequestBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__NextAttribRequestBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__FindAttribRequestBindingLocationByName
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__InsertAttribBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__NextAttribBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__FindAttribBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__FindAttribBindingLocationByName
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__InsertSingleUniform
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
func BindingTable__AddSingleUniformReference
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
func BindingTable__InsertUniformArray
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 ptr GP_NODE
func BindingTable__NextUniformBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__FindClientUniformBindingLocationByName
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func BindingTable__GetNumActiveAttributeBindings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetNumActiveUniformBindings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetSizeActiveUserAttributes
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetSizeActiveVertexUniforms
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetSizeActiveFragmentUniforms
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetSizeActiveAttributes
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetNumActiveVertexSamplers
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetNumActiveFragmentSamplers
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
func BindingTable__GetString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x48
  gcall @X4 __ZN12BindingTableC1Ej @CM 0x80
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
