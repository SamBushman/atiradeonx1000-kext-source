# FAMILY spec: GLDriver Scheduler__* (41 open rows), fork F Dec 20 (gen_gld_ir.py); Dec 27 fork G: Scheduler arg0 = scheduler object (SM_SCH), nodes SM_NODE/SM_NODEB, const-manager rows arg0 = CM_OBJ. NOT G5-run; emulator-measured.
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
  pick 0x30 0 1 0x2000 0x4000 0x10000 0x6000
  pick 0xa8 0 1 100
  set 0x3a0 0
  pick 0x3ac 0
type FM_COMP 0x800 share
  ptr 0x30c FM_TARGET
  ptr 0x374 FM_ARENA
  ptr 0x378 FM_ARENA
  ptr 0x6c4 FM_PROG
  pick 0x658 5 100
  ptr 0x398 CM2_SEL
  ptr 0x3e0 CM_HT
  ptr 0x3e8 CM_HT
  ptr 0x3f0 CM_KEYBUF
  ptr 0x3f4 CM_KEYBUF
type CM2_BLK 0x100 share
type CM2_SEL 0x80 share
  ptr 0x38 CM2_BLK
  ptr 0x3c CM2_BLK
  ptr 0x40 CM2_BLK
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
type FM_VEC 0x40
  set 0x0 4
  set 0x4 2
  ptr 0x8 FM_VDATA
type FM_VDATA 0x40
  ptr 0x0 FM_LEAF
  ptr 0x4 FM_LEAF
type FM_VREG 0x300
  ptr 0x2c FM_VEC
  ptr 0xb0 FM_LEAF
  pick 0x98 0 3 5
  pick 0x178 0 0xffffffff
type FM_LEAF 0x300
  ptr 0x0 FM_VT
  ptr 0x88 FM_OPINFO
  ptr 0x8c FM_VREG 60
  set 0x14 0
type FM_VKEY 0x300
  ptr 0xb0 FM_IRI
  ptr 0x238 FM_COMP
  pick 0x224 0 0x01010101
  pick 0x228 0 0x01010101 0x01000000
  pick 0x22c 0 0x01010101
  pick 0x230 0 0x01010101
  pick 0xa0 0 1 4
  pick 0xa4 0 1 4
  set 0x170 0xffffffff
type FM_BLOCK 0x400 share
  ptr 0x0 FM_VT
type FM_IRI 0x600
  ptr 0x0 FM_VT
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
type SM_MODEL 0x40
  ptr 0x0 FM_VT
type SM_EDGE 0x40
  ptr 0x0 SM_NODE
  ptr 0x4 SM_NODE
  pick 0x8 0 0 1
  pick 0x10 0 1 2
  pick 0x14 0 1 2
  pick 0x1c 0 1
type SM_EDATA 0x40
  ptr 0x0 SM_EDGE
  ptr 0x4 SM_EDGE
  ptr 0x8 SM_EDGE
type SM_EVEC 0x40
  set 0x0 4
  pick 0x4 0 2 2 0 1
  ptr 0x8 SM_EDATA
type SM_NODE 0x100 share
  pick 0xc 0 1 2 5
  pick 0x10 0 1 2 5
  pick 0x14 0 1 2 5
  pick 0x1c 0 1 2
  pick 0x2c 0 1 3
  pick 0x30 0 1 3
  ptr 0x38 FM_IRI
  ptr 0x40 SM_EVEC
  ptr 0x44 SM_EVEC
  pick 0x5c 0 1
type SM_NODEB 0x100
  pick 0xc 0 1 2 5
  pick 0x10 0 1 2 5
  pick 0x14 0 1 2 5
  pick 0x1c 0 1 2
  pick 0x2c 0 1 3
  pick 0x30 0 1 3
  ptr 0x38 FM_IRI
  ptr 0x40 SM_EVEC
  ptr 0x44 SM_EVEC
  pick 0x5c 0 1
type SM_SCH 0x400
  ptr 0x4 FM_PROG
  ptr 0x8 SM_MODEL
  ptr 0xc SM_MODEL
  pick 0x10 0 1 2
  pick 0x20 0 1
  pick 0x24 0 1
  pick 0x2c 0 1 2 3
  pick 0x124 0 1 3
type CM_ELEM 0x400
  ptr 0x0 FM_VT
type CM_BDATA 0x40
  ptr 0x0 CM_ELEM
  ptr 0x4 CM_ELEM
  ptr 0x8 CM_ELEM
type CM_BUCKET 0x40
  set 0x0 4
  pick 0x4 0 1 1 2 0
  ptr 0x8 CM_BDATA
type CM_BARR 0x40
  ptr 0x0 CM_BUCKET
  ptr 0x4 CM_BUCKET
  ptr 0x8 CM_BUCKET
  ptr 0xc CM_BUCKET
type CM_HT 0x40
  set 0x0 4
  ptr 0x8 CM_BARR
  fnq 0xc 2 0 1
  fnq 0x10 4 0 1 2 3
type CM_KEYBUF 0x400
type CM_OBJ 0x100
  ptr 0x0 FM_COMP
  ptr 0x8 CM_HT
  ptr 0xc CM_HT
  ptr 0x10 CM_HT
  ptr 0x14 CM_HT
  ptr 0x28 CM_KEYBUF

func Scheduler__compareNodes
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
  arg 2 ptr SM_NODEB
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__updateFetchBatchMode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__findFreeHwRegister
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__getDependencyLatency
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__computeBlockRegisterSets
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__assignFreshVirtualRegister
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__addDataDependencyEdge
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
  arg 2 ptr SM_NODEB
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
  arg 5 pick 0 1 2 3 4 0x31 0xffffffff
  arg 6 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__createNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_IRI
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__findOrCreateExternalNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_IRI
func Scheduler__expandPresubToAdd
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__copyFetchInEdge
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
  arg 2 ptr SM_NODEB
func Scheduler__hasOtherFlaggedProducer
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__isNodeReady
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__freeNodes
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__computeNodePriorities
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__findFreeTempRegister
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__createCopyNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_IRI
  arg 2 pick 0 1 2 3 4 0x31 0xffffffff
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 ptr FM_IRI
func Scheduler__insertOperandCopy
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__addOperandDependencyEdges
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
  arg 2 ptr FM_IRI
  arg 3 pick 0 1 2 3 4 0x31 0xffffffff
  arg 4 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__transformDotProduct
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__packDotProductCandidates
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__markGlobalValues
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__buildDependencyGraph
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_BLOCK
func Scheduler__buildCoScheduleGroups
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__assignTempRegisters
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__commitBundle
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__allocateRegisterForNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__releaseOperandsOfIssuedNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__issueNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__tryReuseAddressRegister
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__tryReuseLoopIndexLoad
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__enqueueReadyNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__splitAddressRegisterUses
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__advanceCycle
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__onNodeReady
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__selectNextNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 pick 0 1 2 3 4 0x31 0xffffffff
func Scheduler__scheduleCycle
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
func Scheduler__updateSuccessorsAfterIssue
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__issueDeadNode
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr SM_NODE
func Scheduler__scheduleBlock
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
  arg 1 ptr FM_BLOCK
func Scheduler__run
  gcall @IS Compiler__initStaticLocals 0
  arg 0 ptr SM_SCH
