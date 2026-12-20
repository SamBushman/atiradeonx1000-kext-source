# FAMILY spec: libGLProgrammability TParseContext__* (25 open rows), fork F Dec 20 (gen_glp_tpp.py). arg0 = hand-built 0x100 object (no ctor symbol; this+0x14/0x18/0x30/0x34 -> GP_NODE, the only this-fields the bodies read). NOT emulator-verified; first run per the gcall-bootstrap caveat in glp_compilenode_dec19/fr_glp_compilenode.spec (2 trials with FNFUZZ_GCALLDUMP=1).
type GP_NODE 0x200
  objfill 0 0x200
type GP_PC 0x100
  set 0x0 0
  ptr 0x14 GP_NODE
  ptr 0x18 GP_NODE
  ptr 0x30 GP_NODE
  ptr 0x34 GP_NODE
func TParseContext__parseVectorFields
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
func TParseContext__parseMatrixFields
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
func TParseContext__error__tail
  arg 0 ptr GP_PC
func TParseContext__unaryOpError
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
func TParseContext__lValueErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
func TParseContext__integerErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TParseContext__globalErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__reservedErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TParseContext__samplerErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
func TParseContext__structQualifierErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
func TParseContext__parameterSamplerErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
func TParseContext__containsSampler
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
func TParseContext__insertBuiltInArrayAtGlobalLevel
  arg 0 ptr GP_PC
func TParseContext__arrayErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 ptr GP_NODE
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
  arg 8 ptr GP_NODE
  arg 9 pick 0 1 2 3 4 0x1700
  arg 10 ptr GP_NODE
func TParseContext__nonInitErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
func TParseContext__paramErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 ptr GP_NODE
func TParseContext__extensionErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
func TParseContext__findFunction
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__executeInitializer
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
  arg 5 ptr GP_NODE
func TParseContext__canNodeBeRemoved
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
func TParseContext__constructBuiltIn
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 ptr GP_NODE
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__constructStruct
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 ptr GP_NODE
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__addConstMatrixNode
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
func TParseContext__addConstStruct
  arg 0 ptr GP_PC
  arg 1 ptr GP_NODE
  arg 2 ptr GP_NODE
  arg 3 ptr GP_NODE
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__initializeExtensionBehavior
  arg 0 ptr GP_PC
