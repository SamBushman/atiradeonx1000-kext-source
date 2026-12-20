# FAMILY spec: libGLProgrammability Binding__* (23 open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = TPPStreamCompiler built by the compileNode bootstrap. NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).
type GP_NODE 0x200
  objfill 0 0x200
func Binding__CatName
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func Binding__SetNameFromArrayName
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func Binding__IsClientRequest
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetClientRequest
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__IsBuiltIn
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetBuiltIn
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__GetLocation
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetLocation
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func Binding__GetActiveIndex
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetActiveIndex
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__SetOpenGLType
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__GetOpenGLType
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__GetBindingBasicSize
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__GetBindingSlots
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetDecSize
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__SetActualSize
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 pick 0 1 2 3 4 0x1700
func Binding__GetDecSize
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__GetActualSize
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__GetNextBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__GetNextBindingInHash
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
func Binding__SetNextBinding
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func Binding__SetNextBindingInHash
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
  arg 1 ptr GP_NODE
func Binding__GetString
  gcall @IP InitProcess
  gcall @PA __Znwm 0x34
  gcall @X1 __ZN14TPoolAllocatorC1Ebii @PA 1 0x2000 0x10
  gcall @X2 TPoolAllocator__push @PA
  gcall @X3 SetGlobalPoolAllocatorPtr @PA
  gcall @CM __Znwm 0x38
  gcall @X4 __ZN7BindingC1Ev @CM
  arg 0 cell @CM
