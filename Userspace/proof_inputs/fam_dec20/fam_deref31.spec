# Specs for the 31 deref-held GLEngine rows (fork F Dec 20, gen_deref31.py). RUN WITHOUT FNFUZZ_LISTCTX. The dereferenced arg is a real arena object. Not emulator-verified.
type CX_DATA 0x80
  randfill 0 0x80 0x40000000
type VXLIST 0x1000
type VXLH 0x8000
  u32 0x10 0 0
  ptr 0x14 VXLIST
  set 0x18 0x400
type VXTAB 0x400
  randfill 0 0x400 0x40000000

type D_CTX 0x5600
  fnrecw 0x4884
  fnrecw 0x28
  fnrecp 0x4de0
  fnrec1 0x4a08
  pick 0x4858 0x1000 0x2000
  pick 0x485c 0x1000 0x2000
  rand 0x20
  rand 0x24
  rand 0xd8
  u8 0x4df8 0 1
  u16 0x4a10 0x8000 0xffff
  ptr 0x4674 VXTAB
  pick 0x7574 0 0x502
  ptr 0x53e8 VXLH
  set 0x53fc 0x8000
  set 0x5400 0x1c
  set 0x4a6c 0

type D_ENUMS 0x20
  pick 0x0 0 1 2 3 4 0x1700 0x4000 0x1200

type D_REC 0x200
  pick 0x0 0 1 2 3 4 0x1700 0x4000 0x1200
  pick 0x4 0 1 2 3 4 0x1201 0x1700 0x2300
  pick 0x8 0 1 2 3 4 0xde1 0x1700 0x4001
  pick 0xc 0 1 2 4 0x1700 0xde1
  randfill 0x10 0x1f0 0x40000000

type D_VTX 0x400
  randfill 0 0x400 0x40000000

type D_NODE 0x200
  objfill 0 0x200

func _LFSStreamChunkListAddChunk
  arg 0 ptr D_NODE
  arg 1 ptr D_NODE
func _LFSStreamChunkListAddChunk
  arg 0 ptr D_NODE
  arg 1 ptr D_NODE
func _glCombinerParameteriNV_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCombinerParameteriNV_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyColorSubTable_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyColorSubTable_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyColorTable_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyColorTable_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexImage1D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexImage1D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexImage2D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexImage2D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexSubImage1D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glCopyTexSubImage1D_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glDepthRange_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glDepthRange_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glEvalCoord2dv_Exec
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
func _glEvalCoord2dv_Exec
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
func _glEvalMesh2_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glEvalMesh2_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLightfv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLightfv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLighti_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLighti_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLightiv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glLightiv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMapGrid1_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMapGrid1_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMapGrid2_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMapGrid2_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMateriali_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMateriali_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMaterialiv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glMaterialiv_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glNormal3iv_Exec
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
func _glNormal3iv_Exec
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
func _glScissor_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _glScissor_ListExec
  arg 0 ptr D_CTX
  arg 1 ptr D_REC
func _gleClipPoints
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _gleClipPoints
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _gleCreateColorTableLevel
  arg 0 ptr D_CTX
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr D_NODE
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _gleCreateColorTableLevel
  arg 0 ptr D_CTX
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 ptr D_NODE
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _gleFloatFilter3
  arg 0 ptr D_VTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _gleFloatFilter3
  arg 0 ptr D_VTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 pick 0 1 2 3 4 0x1700 0x1701
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
func _gleMap1Vertex3fLoad
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr D_VTX
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr D_NODE
func _gleMap1Vertex3fLoad
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
  arg 4 pick 0 1 2 3 4 0x1700 0x1701
  arg 5 pick 0 1 2 3 4 0x1700 0x1701
  arg 6 ptr D_VTX
  arg 7 pick 0 1 2 3 4 0x1700 0x1701
  arg 8 ptr D_NODE
func _gleMultiVtxTextureCoordGenNormalST
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _gleMultiVtxTextureCoordGenNormalST
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _gleMultiVtxTextureCoordGenNormalSTR
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _gleMultiVtxTextureCoordGenNormalSTR
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 pick 0 1 2 3 4 0x1700 0x1701
func _glePipelineProgramTargetExtactor
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_NODE
func _glePipelineProgramTargetExtactor
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_NODE
func _glePreEvaluateWithDeriv
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr D_VTX
  arg 4 ptr D_VTX
  arg 5 ptr D_NODE
func _glePreEvaluateWithDeriv
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 pick 0 1 2 3 4 0x1700 0x1701
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
  arg 3 ptr D_VTX
  arg 4 ptr D_VTX
  arg 5 ptr D_NODE
func _gleSetFunctionIDToList
  arg 0 ptr D_CTX
  arg 1 ptr D_NODE
  arg 2 ptr D_NODE
func _gleSetFunctionIDToList
  arg 0 ptr D_CTX
  arg 1 ptr D_NODE
  arg 2 ptr D_NODE
func _gleTransformModelviewBlend
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _gleTransformModelviewBlend
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _gleVtxTextureCoordGenNormalST
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _gleVtxTextureCoordGenNormalST
  arg 0 pick 0 1 2 3 4 0x1700 0x1701
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _gleVtxTextureCoordGenNormalSTR
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
func _gleVtxTextureCoordGenNormalSTR
  arg 0 ptr D_CTX
  arg 1 ptr D_VTX
  arg 2 pick 0 1 2 3 4 0x1700 0x1701
