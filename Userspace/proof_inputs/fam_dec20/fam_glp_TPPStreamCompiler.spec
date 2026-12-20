# FAMILY spec: libGLProgrammability TPPStreamCompiler__* (36 open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = TPPStreamCompiler built by the compileNode bootstrap. NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).
type GP_NODE 0x200
  objfill 0 0x200
func TPPStreamCompiler__getVertex
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__getMVP
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__newNodeFromOperand
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__newAddressTemp
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__newReturnValue
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TPPStreamCompiler__newParam
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__newIndirectOperandFromConstant
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TPPStreamCompiler__equalOperands
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__duplicateDestinationSource
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__assignOperands
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__getArrayOffset
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__constructReplicate
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__constructDiagonal
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__constructFromOperand
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__construct
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__FinishScalerSelect
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__LastOperationIndex
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__getNewConstantSourceVar
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__getConstantAsSourceVar
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__generateAddressLoad
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__getOperandAsDestVar
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__getOperandAsSourceVar
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__removeOrphanedCompilerTemp
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TPPStreamCompiler__copyPropagateCompilerTemp
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TPPStreamCompiler__parseIntermediateTree
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__error
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__warning
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__dumpSymbolTableInfo
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__reportStats
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__compile
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func TPPStreamCompiler__getStatsString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__getPPStreamString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__getShaderToProgramString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
func TPPStreamCompiler__setOpimizationLevel
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__setDebugOptions
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func TPPStreamCompiler__getPPStream
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x100
  gcall @X4 __ZN17TPPStreamCompilerC1E11EShLanguagei @CM 1 0
  gcall @X5 TPPStreamCompiler__reset @CM
  arg 0 cell @CM
