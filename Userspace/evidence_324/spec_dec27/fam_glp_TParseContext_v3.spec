# FAMILY spec v3 (v2 lacked type NCTD -> graphspec 'no type NCTD', all st=99): libGLProgrammability TParseContext__* — fork G Dec 27, from H j241 first faults (REPAIR). See spec_dec27/tpc_j241/README.md
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
gset SRD_a7b7ba1c &NCTD
type GP_VT 0x100 share
  fnq 0x0 2 0 1
  fnq 0x4 2 0 1
  fnq 0x8 2 0 1
  fnq 0xc 2 0 1
  fnq 0x10 2 0 1
  fnq 0x14 2 0 1
  fnq 0x18 2 0 1
  fnq 0x1c 2 0 1
  fnq 0x20 2 0 1
  fnq 0x24 2 0 1
  fnq 0x28 2 0 1
  fnq 0x2c 2 0 1
  fnq 0x30 2 0 1
  fnq 0x34 2 0 1
  fnq 0x38 2 0 1
  fnq 0x3c 2 0 1
  fnq 0x40 2 0 1
  fnq 0x44 2 0 1
  fnq 0x48 2 0 1
  fnq 0x4c 2 0 1
  fnq 0x50 2 0 1
  fnq 0x54 2 0 1
  fnq 0x58 2 0 1
  fnq 0x5c 2 0 1
  fnq 0x60 2 0 1
  fnq 0x64 2 0 1
  fnq 0x68 2 0 1
  fnq 0x6c 2 0 1
  fnq 0x70 2 0 1
  fnq 0x74 2 0 1
  fnq 0x78 2 0 1
  fnq 0x7c 2 0 1
  fnq 0x80 2 0 1
  fnq 0x84 2 0 1
  fnq 0x88 2 0 1
  fnq 0x8c 2 0 1
  fnq 0x90 2 0 1
  fnq 0x94 2 0 1
  fnq 0x98 2 0 1
  fnq 0x9c 2 0 1
  fnq 0xa0 2 0 1
  fnq 0xa4 2 0 1
  fnq 0xa8 2 0 1
  fnq 0xac 2 0 1
  fnq 0xb0 2 0 1
  fnq 0xb4 2 0 1
  fnq 0xb8 2 0 1
  fnq 0xbc 2 0 1
  fnq 0xc0 2 0 1
  fnq 0xc4 2 0 1
  fnq 0xc8 2 0 1
  fnq 0xcc 2 0 1
  fnq 0xd0 2 0 1
  fnq 0xd4 2 0 1
  fnq 0xd8 2 0 1
  fnq 0xdc 2 0 1
  fnq 0xe0 2 0 1
  fnq 0xe4 2 0 1
  fnq 0xe8 2 0 1
  fnq 0xec 2 0 1
  fnq 0xf0 2 0 1
  fnq 0xf4 2 0 1
  fnq 0xf8 2 0 1
  fnq 0xfc 2 0 1
type GP_OBJ 0x200
  ptr 0x0 GP_VT
  randfill 0x4 0x1fc 8
type GP_CHARS 0x80 share
  set 0x0 0
  set 0x4 0x40
  set 0x8 1
type GP_SINK 0x40 share
  ptr 0x0 GP_CHARS 100 0xc
  pick 0x4 0 2 4 6
type GP_LEVEL 0x40 share
  set 0x0 0
type GP_LEVELS 0x40 share
  ptr 0x0 GP_LEVEL
  ptr 0x4 GP_LEVEL
  ptr 0x8 GP_LEVEL
type GP_SYMTAB 0x20 share
  ptr 0x0 GP_LEVELS
  ptr 0x4 GP_LEVELS 100 0xc
type GP_PC 0x100
  ptr 0x4 GP_SYMTAB
  ptr 0x8 GP_SINK
  ptr 0x14 GP_OBJ
  ptr 0x18 GP_OBJ
  ptr 0x30 GP_OBJ
  ptr 0x34 GP_OBJ

func TParseContext__addConstMatrixNode
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
func TParseContext__addConstStruct
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__arrayErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
  arg 8 ptr GP_OBJ
  arg 9 pick 0 1 2 3 4 0x1700
  arg 10 ptr GP_OBJ
func TParseContext__canNodeBeRemoved
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
func TParseContext__constructBuiltIn
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
  arg 4 str glsl_x
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__constructStruct
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__containsSampler
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
func TParseContext__executeInitializer
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 ptr GP_OBJ
  arg 4 ptr GP_OBJ
  arg 5 ptr GP_OBJ
func TParseContext__extensionErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 str glsl_x
func TParseContext__findFunction
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__globalErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 str glsl_x
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__initializeExtensionBehavior
  arg 0 ptr GP_PC
func TParseContext__insertBuiltInArrayAtGlobalLevel
  arg 0 ptr GP_PC
func TParseContext__integerErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 str glsl_x
func TParseContext__lValueErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 str glsl_x
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
func TParseContext__nonInitErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 ptr GP_OBJ
func TParseContext__paramErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 ptr GP_OBJ
func TParseContext__parameterSamplerErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
func TParseContext__parseMatrixFields
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
func TParseContext__parseVectorFields
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
func TParseContext__reservedErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
func TParseContext__samplerErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 str glsl_x
func TParseContext__structQualifierErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
func TParseContext__unaryOpError
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 str glsl_x
  arg 3 pick 0 1 2 3 4 0x1700
