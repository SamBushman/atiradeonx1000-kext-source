# FAMILY spec: GLDriver Program__* (105 open rows), fork F Dec 20 (gen_gld_ir.py). Object model in the generator docstring. NOT G5-run; emulator-measured per member in fam_gld_Program.measure.tsv.
type FM_ARENA 0x4000 share
  self 0x8 0x100
  self 0x10 0x3f00
type FM_OPCT 0x400 share
  pick 0x0 0 4
  pick 0x38 0 4
  pick 0x70 0 4
  pick 0xa8 0 4
  pick 0xe0 0 4
type FM_TVT 0x400 share
  fnqp 0x16c 3 FM_OPCT
type FM_TARGET 0x80 share
  ptr 0x0 FM_TVT
  pick 0x2c 1 100
type FM_PROG 0x4000 share
  ptr 0x8 FM_COMP
  ptr 0x384 FM_BLKA
  ptr 0x388 FM_BLKB
  ptr 0x394 FM_PDATA 50
  ptr 0x398 FM_PDATA 50
  ptr 0x3bc FM_BITSET
  pick 0xa8 0 1 100
  set 0x3a0 0
  pick 0x3ac 0
type FM_COMP 0x800 share
  ptr 0x3f0 FM_PSET
  ptr 0x3f4 FM_PSET
  ptr 0x3e0 FM_HTAB
  ptr 0x3e4 FM_HTAB
  ptr 0x3e8 FM_HTAB
  ptr 0x3d8 FM_VECT
  ptr 0x30c FM_TARGET
  ptr 0x374 FM_ARENA
  ptr 0x378 FM_ARENA
  ptr 0x6c4 FM_PROG
  pick 0x658 5 100
type FM_OPINFO 0x40 share
  pick 0x8 0 1 2 0x31 0xfb 0x1f
  ptr 0xc FM_COMP
type FM_VT 0x400 share
  fnq 0x14 1 1 2 3
  fnq 0x40 4 0 1
  fnq 0x50 2 0 1
  fnq 0x74 3 0 1
  fnq 0x0 2 0 1
  fnq 0x4 2 0 1
  fnq 0x8 2 0 1
  fnq 0xc 2 0 1
  fnq 0x10 2 0 1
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
  fnq 0x44 2 0 1
  fnq 0x48 2 0 1
  fnq 0x4c 2 0 1
  fnq 0x54 2 0 1
  fnq 0x58 2 0 1
  fnq 0x5c 2 0 1
  fnq 0x60 2 0 1
  fnq 0x64 2 0 1
  fnq 0x68 2 0 1
  fnq 0x6c 2 0 1
  fnq 0x70 2 0 1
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
  fnq 0x100 2 0 1
  fnq 0x104 2 0 1
  fnq 0x108 2 0 1
  fnq 0x10c 2 0 1
  fnq 0x110 2 0 1
  fnq 0x114 2 0 1
  fnq 0x118 2 0 1
  fnq 0x11c 2 0 1
  fnq 0x120 2 0 1
  fnq 0x124 2 0 1
  fnq 0x128 2 0 1
  fnq 0x12c 2 0 1
  fnq 0x130 2 0 1
  fnq 0x134 2 0 1
  fnq 0x138 2 0 1
  fnq 0x13c 2 0 1
  fnq 0x140 2 0 1
  fnq 0x144 2 0 1
  fnq 0x148 2 0 1
  fnq 0x14c 2 0 1
  fnq 0x150 2 0 1
  fnq 0x154 2 0 1
  fnq 0x158 2 0 1
  fnq 0x15c 2 0 1
  fnq 0x160 2 0 1
  fnq 0x164 2 0 1
  fnq 0x168 2 0 1
  fnq 0x16c 2 0 1
  fnq 0x170 2 0 1
  fnq 0x174 2 0 1
  fnq 0x178 2 0 1
  fnq 0x17c 2 0 1
  fnq 0x180 2 0 1
  fnq 0x184 2 0 1
  fnq 0x188 2 0 1
  fnq 0x18c 2 0 1
  fnq 0x190 2 0 1
  fnq 0x194 2 0 1
  fnq 0x198 2 0 1
  fnq 0x19c 2 0 1
  fnq 0x1a0 2 0 1
  fnq 0x1a4 2 0 1
  fnq 0x1a8 2 0 1
  fnq 0x1ac 2 0 1
  fnq 0x1b0 2 0 1
  fnq 0x1b4 2 0 1
  fnq 0x1b8 2 0 1
  fnq 0x1bc 2 0 1
  fnq 0x1c0 2 0 1
  fnq 0x1c4 2 0 1
  fnq 0x1c8 2 0 1
  fnq 0x1cc 2 0 1
  fnq 0x1d0 2 0 1
  fnq 0x1d4 2 0 1
  fnq 0x1d8 2 0 1
  fnq 0x1dc 2 0 1
  fnq 0x1e0 2 0 1
  fnq 0x1e4 2 0 1
  fnq 0x1e8 2 0 1
  fnq 0x1ec 2 0 1
  fnq 0x1f0 2 0 1
  fnq 0x1f4 2 0 1
  fnq 0x1f8 2 0 1
  fnq 0x1fc 2 0 1
type FM_BUF 0x40
  objfill 0 0x40
type FM_VEC 0x40
  set 0x0 4
  set 0x4 2
  ptr 0x8 FM_VDATA
type FM_VDATA 0x40
  ptr 0x0 FM_LEAF0
  ptr 0x4 FM_LEAF0
type FM_VREG 0x200
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_LEAF0 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  set 0x14 0
type FM_LEAF 0x100
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG 50
  set 0x14 0
type FM_VKEY 0x240
  ptr 0xb0 FM_IRIL
  ptr 0x238 FM_COMP
  pick 0x224 0 0x01010101
  pick 0x228 0 0x01010101 0x01000000
  pick 0x22c 0 0x01010101
  pick 0x230 0 0x01010101
  pick 0xa0 0 1 4
  pick 0xa4 0 1 4
  set 0x170 0xffffffff
  pick 0x168 0 1 2 0xffffffff
  pick 0x16c 0 1 2 0xffffffff
  pick 0x174 0 1 2 0xffffffff
  pick 0x178 0 1 2 0xffffffff
  pick 0x17c 0 1 2 0xffffffff
  pick 0x180 0 1 2 0xffffffff
  pick 0x184 0 1 2 0xffffffff
  pick 0x188 0 1 2 0xffffffff
  pick 0x18c 0 1 2 0xffffffff
  pick 0x190 0 1 2 0xffffffff
  pick 0x194 0 1 2 0xffffffff
  pick 0x198 0 1 2 0xffffffff
  pick 0x19c 0 1 2 0xffffffff
  pick 0x1a0 0 1 2 0xffffffff
  pick 0x1a4 0 1 2 0xffffffff
  u32 0x20 0 3
  u32 0x24 0 3
  u32 0x28 0 3
  u32 0x2c 0 3
type FM_BLKB 0x400
  ptr 0x0 FM_VT
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_BLKA 0x400
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_VECT 0x20
  set 0x0 0x20
  set 0x4 0
  ptr 0x8 FM_VDAT
type FM_VDAT 0x100
type FM_PSET 0x400
type FM_HTAB 0x40
  set 0x0 1
  ptr 0x8 FM_BKTS
  fnq 0xc 2 0 1
  fnq 0x10 3 0 1
type FM_BKTS 0x10
  ptr 0x0 FM_BKT 60
type FM_BKT 0x20
  set 0x0 4
  u32 0x4 0 2
  ptr 0x8 FM_VDAT
type FM_DLN 0x40
type FM_PDATA 0x100
type FM_BITSET 0x100
  u32 0x0 1 3
  u32 0x4 0 40
type FM_BLOCK 0x400 share
  ptr 0x0 FM_VT
  ptr 0x8 FM_BLKB
  ptr 0xcc FM_DLN
  ptr 0xf4 FM_VECT
  ptr 0xf8 FM_VECT
type FM_IRI 0x1c0
  ptr 0x0 FM_VT
  ptr 0x4 FM_IRIL
  ptr 0x8 FM_IRIL
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG
  ptr 0x90 FM_LEAF 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG
  ptr 0xa8 FM_LEAF 70
  ptr 0xbc FM_VREG
  ptr 0xc0 FM_LEAF 70
  ptr 0xd4 FM_VREG
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77

type FM_VREG0 0x200
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF0
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_IRIL 0x1c0
  ptr 0x0 FM_VT
  pick 0x14 0 2 0x200
  pick 0x84 0
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG0
  ptr 0x90 FM_LEAF0 70
  pick 0x94 0 0x3039
  pick 0x98 0 3 5
  pick 0x9c 0 0x01000000 0x01010101 0x00010000
  ptr 0xa4 FM_VREG0
  ptr 0xa8 FM_LEAF0 70
  ptr 0xbc FM_VREG0
  ptr 0xc0 FM_LEAF0 70
  ptr 0xd4 FM_VREG0
  pick 0xa0 0 2 1 3
  pick 0xb8 0 2 1 3
  pick 0xd0 0 2 1 3
  pick 0x10 0 0x01010101 0x00010101
  ptr 0x158 FM_BLOCK
  set 0x14c 0x77

func Program__forwardMulOperandToUsers
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__allocateBitSetIndex
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__ensureVRegType13
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__registerFileOfIlType
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__freeWorkArrays
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__storeDominatorOrder
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Program__getDominatorInfo
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__getBlocksArray
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__countInstructions
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__findBranchingBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__splitMixedSourceKinds
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__freezeVRegs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__propagateBlockFlagsFromSuccessors
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__insertMovAfter
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
func Program__insertEntryInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__dtor_ecfac
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__dtor_ed124
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__beginPass
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__groupLoadsIntoProjections
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__ctor_edd98
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_COMP
func Program__ctor_ee29c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_COMP
func Program__buildBlockArrayByKey
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__addInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__pinInputRegisters
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__emitDepthExportScale
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__expandSpecialDestinations
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__splitExports
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__initAndTranslate
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__appendToVector3c8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__removeInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__orderBlocksByDfs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__insertExitMarkerAndFlagBlocks
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__trimOutputChain
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__forwardMovIntoConsumers
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Program__foldKind6IntoKind7Inst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
func Program__propagateMovThroughUses
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Program__dumpConstantRegisters
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_COMP
func Program__findOrCreateConstInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Program__computeDominators
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__applySourceTokenToOperand
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3
  arg 4 ptr FM_IRIL
func Program__emitClampPair
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Program__createInstForIlOpcode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Program__appendInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_BLOCK
func Program__emitInputMerge
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
  arg 6 pick 0 1 2 3 4 0x31 0xffffffff
func Program__lowerDestinationToken
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
func Program__createIfBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRIL
  arg 5 ptr FM_IRIL
  arg 6 pick 0 1 2 3 4 0x31 0xffffffff
func Program__createConstantVReg
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRI
func Program__loadDefaultConstants
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__translateILInstruction
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRI
  arg 4 ptr FM_IRIL
  arg 5 ptr FM_IRIL
  arg 6 ptr FM_IRIL
func Program__translateILStream
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__emitLoadVertexAttr
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_PROG
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_IRI
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
func Program__assignHwRegsToVertexLoads
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_PROG
func Program__callBackendFinish
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__classifyExportInsts
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__countUsedInterpolatorSlots
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_COMP
func Program__renumberExportInsts
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Program__bindLinkRecordsToSlots
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRI
func Program__collectExportEntry
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__packInterpolatorEntries
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
func Program__packPsInputs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__noSuccessorHasMultipleSuccessors
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__isPreassignedHwReg
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__insertPhiNodes
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__tryEliminateRedundantCopy
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_BLOCK
func Program__computeHoistWeights
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__foldUselessPhis
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__sequentializeParallelCopies
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRI
  arg 4 ptr FM_IRIL
  arg 5 ptr FM_IRIL
  arg 6 ptr FM_IRIL
  arg 7 ptr FM_IRIL
func Program__eliminatePhiCopies
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__hoistInstructions
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__runSsaPipeline
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__decodeRegisterKey
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_IRI
  arg 4 ptr FM_IRI
func Program__mergeBlockWithSuccessor
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_BLOCK
func Program__emitMovFromField8c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
  arg 2 ptr FM_PROG
func Program__emitMovFromFieldA4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_PROG
func Program__removeUnreachableBlocks
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__collapseIfRegion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
func Program__hasKillTexture
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__isTrivialBranchRegion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
func Program__rebaseInstRegisters
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_PROG
func Program__removeDeadRegion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_IRI
func Program__detachRegion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Program__foldConstantIfRegion
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_IRIL
func Program__getOrCreateLandingBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
func Program__splitCriticalEdges
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_BLOCK
  arg 2 ptr FM_IRI
func Program__predicatePendingIfs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__unrollLoop
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_BLOCK
  arg 3 ptr FM_IRI
  arg 4 ptr FM_IRI
  arg 5 ptr FM_IRIL
func Program__isRegionTrivial
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
func Program__appendLoadFa
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_COMP
func Program__prependLoad79
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_COMP
func Program__insertMemLoadFbAfter
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRI
  arg 5 ptr FM_COMP
func Program__freeBlockBitsets
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__finishUsevectorChain
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 ptr FM_PROG
func Program__moveInterpFetchesOutOfIfs
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__collectRewriteCandidates_00139d40
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__computeLaneInsertWords_0013a8a4
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__hoistFetchInsts
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__eliminateDeadInstsAndRecountUses
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__runPeepholeRewrite
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__scanUsevectorChains
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__cloneProducersPerBlock_0013d3b8
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__rewriteAttribShaderInsts_0013da3c
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__combineInstPairs_0013fc38
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
func Program__findOrInsertEquivalentInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
func Program__eliminateRedundantInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_BLOCK
  arg 3 ptr FM_IRI
func Program__valueNumberInst
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 ptr FM_IRIL
  arg 4 ptr FM_BLOCK
func Program__interpSlotOfIlType
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__laneKindOfIlType
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Program__laneKindOfInterpSlot
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr FM_PROG
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
