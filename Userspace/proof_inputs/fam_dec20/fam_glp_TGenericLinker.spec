# FAMILY spec: libGLProgrammability TGenericLinker__* (35 open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = TPPStreamCompiler built by the compileNode bootstrap. NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).
type GP_NODE 0x200
  objfill 0 0x200
func TGenericLinker__FindChunkDelta
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TGenericLinker__MergeCompilers
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TGenericLinker__CreateFromStreamWithSymbolTableUpdate
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TGenericLinker__RemoveUnreachableFunctions
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__RemoveUnusedRegisters
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__RemoveExtraVertexOutputs
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__FixOutputReads
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__OptimizeFunctionIO
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__GetBindingTableString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__GetFullTableString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__ReportStats
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__InsertClientAttribBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TGenericLinker__AddAttribBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 pick 0 1 2 3 4 0x1700
func TGenericLinker__CollectAttributeBindings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__RemapVertexAttributes
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__AllocateTextureUnitsForVaryings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__CoalesceCommonUniforms
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__BuildUniformRemapTables
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__InsertUniformBindingFromSymbol
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
func TGenericLinker__CollectUniformBindings
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__CreateFunctionTable
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TGenericLinker__BuildSymbolTableList
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
func TGenericLinker__BuildProcessingComponents
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TGenericLinker__getShaderLocalParamRemapTable
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TGenericLinker__attributeBindingRequest
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TGenericLinker__getActiveUniform
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
  arg 5 ptr GP_NODE
  arg 6 ptr GP_NODE
func TGenericLinker__getUniformTypeInfo
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
func TGenericLinker__getActiveAttrib
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
  arg 5 ptr GP_NODE
  arg 6 ptr GP_NODE
func TGenericLinker__reset
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__link
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
func TGenericLinker__getStatsString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__getPPStreamString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__getShaderToProgramString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__getTableString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
func TGenericLinker__getAsLinker
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x88
  gcall @X4 __ZN14TGenericLinkerC1Ei @CM 0
  gcall @X5 TGenericLinker__reset @CM
  arg 0 cell @CM
