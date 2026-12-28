# FAMILY spec v6 (v4 + `_cpp` modelled through the existing FNFUZZ_DATA symbol `_cpp` (data_glp2_b7.tsv names both images' _cpp); two-level object so findFunction's **_cpp+0x158 read is valid; v5's SRD_a7b7b014 line was WRONG: bogus rebuilt address, poked stock a7b7b014 only)
# FAMILY spec v4 base (v3 + rb-tree/symbol-table/string/vcall-pointer models from j256 fault table): libGLProgrammability TParseContext__* — fork G Dec 27, from H j241 first faults (REPAIR). See spec_dec27/tpc_j241/README.md
type NCPAGE 0x800
type NCPOOL 0x40 share
  set 0x4 0x800
  set 0xc 0x7
  set 0x14 0x10
  ptr 0x1c NCPAGE
type NCTD 0x10
  ptr 0x0 NCPOOL
gset SRD_a7b7ba1c &NCTD
type CPPB 0x400
  set 0x158 0
type CPPA 0x400
  ptr 0x0 CPPB
  set 0x158 0
gset _cpp &CPPA
type GP_VT 0x100 share
  fnqp 0x0 0 GP_OBJ 70
  fnqp 0x4 1 GP_OBJ 70
  fnqp 0x8 2 GP_OBJ 70
  fnqp 0xc 3 GP_OBJ 70
  fnqp 0x10 4 GP_OBJ 70
  fnqp 0x14 5 GP_OBJ 70
  fnqp 0x18 6 GP_OBJ 70
  fnqp 0x1c 7 GP_OBJ 70
  fnqp 0x20 8 GP_OBJ 70
  fnqp 0x24 9 GP_OBJ 70
  fnqp 0x28 10 GP_OBJ 70
  fnqp 0x2c 11 GP_OBJ 70
  fnqp 0x30 12 GP_OBJ 70
  fnqp 0x34 13 GP_OBJ 70
  fnqp 0x38 14 GP_OBJ 70
  fnqp 0x3c 15 GP_OBJ 70
  fnqp 0x40 0 GP_OBJ 70
  fnqp 0x44 1 GP_OBJ 70
  fnqp 0x48 2 GP_OBJ 70
  fnqp 0x4c 3 GP_OBJ 70
  fnqp 0x50 4 GP_OBJ 70
  fnqp 0x54 5 GP_OBJ 70
  fnqp 0x58 6 GP_OBJ 70
  fnqp 0x5c 7 GP_OBJ 70
  fnqp 0x60 8 GP_OBJ 70
  fnqp 0x64 9 GP_OBJ 70
  fnqp 0x68 10 GP_OBJ 70
  fnqp 0x6c 11 GP_OBJ 70
  fnqp 0x70 12 GP_OBJ 70
  fnqp 0x74 13 GP_OBJ 70
  fnqp 0x78 14 GP_OBJ 70
  fnqp 0x7c 15 GP_OBJ 70
  fnqp 0x80 0 GP_OBJ 70
  fnqp 0x84 1 GP_OBJ 70
  fnqp 0x88 2 GP_OBJ 70
  fnqp 0x8c 3 GP_OBJ 70
  fnqp 0x90 4 GP_OBJ 70
  fnqp 0x94 5 GP_OBJ 70
  fnqp 0x98 6 GP_OBJ 70
  fnqp 0x9c 7 GP_OBJ 70
  fnqp 0xa0 8 GP_OBJ 70
  fnqp 0xa4 9 GP_OBJ 70
  fnqp 0xa8 10 GP_OBJ 70
  fnqp 0xac 11 GP_OBJ 70
  fnqp 0xb0 12 GP_OBJ 70
  fnqp 0xb4 13 GP_OBJ 70
  fnqp 0xb8 14 GP_OBJ 70
  fnqp 0xbc 15 GP_OBJ 70
  fnqp 0xc0 0 GP_OBJ 70
  fnqp 0xc4 1 GP_OBJ 70
  fnqp 0xc8 2 GP_OBJ 70
  fnqp 0xcc 3 GP_OBJ 70
  fnqp 0xd0 4 GP_OBJ 70
  fnqp 0xd4 5 GP_OBJ 70
  fnqp 0xd8 6 GP_OBJ 70
  fnqp 0xdc 7 GP_OBJ 70
  fnqp 0xe0 8 GP_OBJ 70
  fnqp 0xe4 9 GP_OBJ 70
  fnqp 0xe8 10 GP_OBJ 70
  fnqp 0xec 11 GP_OBJ 70
  fnqp 0xf0 12 GP_OBJ 70
  fnqp 0xf4 13 GP_OBJ 70
  fnqp 0xf8 14 GP_OBJ 70
  fnqp 0xfc 15 GP_OBJ 70
type GP_OBJ 0x200 share
  ptr 0x0 GP_VT
  randfill 0x4 0x1fc 8
type GP_CHARS 0x80 share
  set 0x0 0
  set 0x4 0x40
  set 0x8 1
type GP_SINK 0x40 share
  ptr 0x0 GP_CHARS 100 0xc
  pick 0x4 0 2 4 6
type GP_REP 0x40 share
  set 0x0 4
  set 0x4 8
  set 0x8 1
  istr 0xc abcd
type GP_STRREF 0x20 share
  ptr 0x0 NCPOOL
  ptr 0x4 GP_REP 100 0xc
type GP_NODE 0x40 share
  set 0x0 0
  ptr 0x4 GP_HDR
  set 0x8 0
  set 0xc 0
  ptr 0x14 GP_REP 100 0xc
  ptr 0x18 GP_OBJ
type GP_HDR 0x40 share
  set 0x0 0
  ptr 0x4 GP_NODE 50
  self 0x8 0
  self 0xc 0
type GP_VEC 0x20 share
  set 0x0 0
  set 0x4 0
  set 0x8 0
type GP_PT 0x40 share
  ptr 0x0 GP_OBJ
  ptr 0x4 GP_OBJ
  ptr 0x8 GP_OBJ
  ptr 0xc GP_OBJ
type GP_LEVEL 0x40 share
  ptr 0x4 GP_HDR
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
  ptr 0x34 GP_HDR

func TParseContext__addConstMatrixNode
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
func TParseContext__addConstStruct
  arg 0 ptr GP_PC
  arg 1 ptr GP_STRREF
  arg 2 ptr GP_OBJ
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
func TParseContext__arrayErrorCheck
  arg 0 ptr GP_PC
  arg 1 ptr GP_OBJ
  arg 2 ptr GP_STRREF
  arg 3 ptr GP_PT
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
  arg 7 pick 0 1 2 3 4 0x1700
  arg 8 ptr GP_VEC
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
  arg 2 ptr GP_STRREF
  arg 3 ptr GP_PT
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
  arg 2 ptr GP_STRREF
  arg 3 ptr GP_PT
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
  arg 1 ptr GP_STRREF
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
func TParseContext__parseVectorFields
  arg 0 ptr GP_PC
  arg 1 ptr GP_STRREF
  arg 2 pick 0 1 2 3 4 0x1700
  arg 3 ptr GP_OBJ
  arg 4 pick 0 1 2 3 4 0x1700
func TParseContext__reservedErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_STRREF
func TParseContext__samplerErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_PT
  arg 3 str glsl_x
func TParseContext__structQualifierErrorCheck
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 ptr GP_PT
  arg 3 pick 0 1 2 3 4 0x1700
  arg 4 pick 0 1 2 3 4 0x1700
  arg 5 pick 0 1 2 3 4 0x1700
  arg 6 pick 0 1 2 3 4 0x1700
func TParseContext__unaryOpError
  arg 0 ptr GP_PC
  arg 1 pick 0 1 2 3 4 0x1700
  arg 2 str glsl_x
  arg 3 ptr GP_STRREF
