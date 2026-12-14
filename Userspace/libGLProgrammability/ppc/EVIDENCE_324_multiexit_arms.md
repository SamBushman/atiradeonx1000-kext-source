# #324 multi-exit / jump-table evidence (final-image review, Dec 13)

Source of the tables: `r1tally/exit_values_jt_full.py` (stock disassembly; follows jump-table targets: `.long` offsets after `bctr`, base = bctr pc+4). Per arm = the abstract r3 source set from that arm to the function exit(s); sources: ARG3 (entry r3), CALL@pc (result of the call at stock pc), LOAD (loaded word), TAIL.

## Jump-table functions in the 154-function set (18)

| function | arms (table entries) | distinct arm targets | result |
|---|---|---|---|
| _AddOpToJumpTable | 33 | 2 | REVERTED to open: arms to 0x97c05ea0 may end with ARG3, the call at 0x97c05f78 or a loaded word (LOAD): not a call/arg-only source set |
| _Blockify | 66 | 8 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _EmulateOp | 239 | 71 | REVERTED to open: 71 arm targets, 37 distinct call sources, each arm followed by 10-36 possible shared tail calls; r3 at exit = last call executed, not expressible by a hand edit with a frame-neutral gate |
| _GetRegisterTypeInfo | 5 | 5 | FIXED: arms 0-3 return the chunk call result (4 call sites tracked in rr_), arm 4 and default return the entry arg |
| _InterpreterRasterOpMachine_Blending | 10 | 10 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _PPCRuntimeCompilerTestConditionRegisterAV | 8 | 8 | FIXED: arms 1-6 each end in one SwizzleRegisterAV call whose result is the exit r3 (6 sites tracked), arms 0/7/default entry arg |
| _PPStreamChunkGetStream | 12 | 4 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| DeleteLinker | 0 | 0 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| DeleteCompiler | 0 | 0 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| TIntermUnary__traverse | 0 | 0 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| TIntermSymbol__traverse | 0 | 0 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| TGenericLinker__RemoveUnreachableFunctions | 6 | 6 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| TIntermConstantUnion__traverse | 0 | 0 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _InterpreterRasterOpMachineCalculateBlendingFactors | 15 | 15 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _InterpreterRasterOpMachineUpdateStencilBuffer | 8 | 8 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _UpdateScope | 23 | 3 | count-level match only: the C assigns rr_ at at least as many call sites as the stock has call sources (per-site mapping read, not machine-checked); arm sources are entry arg / the same call set for every arm |
| _UnrollConstantLoopsSimple | 31 | 3 | reverted earlier (class C) |
| yylex | 148 | 145 | not my edit (yylex returns token) |

## Arm tables

### _GetRegisterTypeInfo

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97c0b760 | 0 | ARG3, CALL@97c0b768 |
| 0x97c0b7a4 | 1 | ARG3, CALL@97c0b8d8 |
| 0x97c0b7ac | 2 | ARG3, CALL@97c0b7b4, CALL@97c0b808 |
| 0x97c0b8d0 | 3 | ARG3, CALL@97c0b8d8 |
| 0x97c0b90c | 4 | ARG3 |

### _PPCRuntimeCompilerTestConditionRegisterAV

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97bdb264 | 0 | ARG3 |
| 0x97bdb274 | 1 | ARG3, CALL@97bdb294 |
| 0x97bdb2a4 | 2 | ARG3, CALL@97bdb2c4 |
| 0x97bdb2d8 | 3 | ARG3, CALL@97bdb2f8 |
| 0x97bdb308 | 4 | ARG3, CALL@97bdb328 |
| 0x97bdb380 | 5 | ARG3, CALL@97bdb3a0 |
| 0x97bdb3c4 | 6 | ARG3, CALL@97bdb3e4 |
| 0x97bdb418 | 7 | ARG3 |

### _Blockify

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97c0ad00 | 0,9,10,11,12,13,15,16,30,31,32 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ad08 | 1 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0acf8 | 2,14 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ad1c | 3,4,5,6,7,8,17,18,19,20,21,22,23,24... | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ae3c | 0,9,10,11,12,13,15,16,30,31,32 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ae48 | 1 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ae34 | 2,14 | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |
| 0x97c0ae60 | 3,4,5,6,7,8,17,18,19,20,21,22,23,24... | CALL@97c0ae74, CALL@97c0aecc, CALL@97c0afa0, CALL@97c0b018, CALL@97c0b02c |

### _InterpreterRasterOpMachine_Blending

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97bd7140 | 0 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7194 | 1 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd71e0 | 2 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7238 | 3 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd727c | 4 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7300 | 0 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd731c | 1 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7334 | 2 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7354 | 3 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |
| 0x97bd7368 | 4 | CALL@97bd6ed8, CALL@97bd709c, CALL@97bd70c0, CALL@97bd70ec |

### TGenericLinker__RemoveUnreachableFunctions

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97bb35f4 | 0 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |
| 0x97bb35b4 | 1 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |
| 0x97bb35c0 | 2 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |
| 0x97bb35cc | 3 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |
| 0x97bb35d8 | 4 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |
| 0x97bb35e4 | 5 | ARG3, CALL@97bb342c, CALL@97bb3474, CALL@97bb37a4 |

### _AddOpToJumpTable

| arm entry (stock pc) | table indexes | r3 sources reaching the exit |
|---|---|---|
| 0x97c05ea0 | 0,1,9,10,11,12,13,15,16,30,31,32 | ARG3, CALL@97c05f78, LOAD |
| 0x97c05fbc | 2,3,4,5,6,7,8,14,17,18,19,20,21,22... | ARG3 |

## Multi-exit functions in the 154 set (standard (d): class A needs every distinct exit source exercised)

function	class	distinct exit sources (ZERO excluded)	sources
_AddOpToJumpTable	INCIDENTAL	3	ARG3 CALL@97c05f78 LOAD
_AddToAvailableCopyTable	RESOLVED	3	ARG3 CALL@97c06cd4 CALL@97c06ddc
_Blockify	RESOLVED	5	CALL@97c0ae74 CALL@97c0aecc CALL@97c0afa0 CALL@97c0b018 CALL@97c0b02c
_BuildGenKill	RESOLVED	5	ARG3 CALL@97c09090 CALL@97c090ec CALL@97c09100 CALL@97c09150
_BuildInterferenceSets	RESOLVED	2	ARG3 CALL@97c09428
_BuildLiveOut	RESOLVED	2	ARG3 CALL@97c09270
_CheckRemoveAvailableCopyTable	RESOLVED	6	ARG3 ARG3@97c06fe0 ARG3@97c07024 ARG3@97c0710c ARG3@97c07150 CALL@97c06f7c
_ClearDestedOpRegisters	RESOLVED	4	ARG3 CALL@97c0c794 CALL@97c0c7c4 CALL@97c0c7e4
_ClearRegisterState	RESOLVED	2	CALL@97c0c898 CALL@97c0c8bc
_DeadCodeEliminationSimple	RESOLVED	2	ARG3 CALL@97c0983c
_EmulateOp	RESOLVED	37	CALL@97c0ca90 CALL@97c0cd20 CALL@97c0ce30 CALL@97c0ceb4 CALL@97c0cf0c CALL@97c0cf54 CALL@97c0d174 CALL@97c0d1e8 CALL@97c0d204 CALL@97c0d31c CALL@97c0d328 CALL@97c0d35c CALL@97c0d398 CALL@97c0d3d8 CALL@97c0d498 CALL@97c0d4c0 CALL@97c0d518 CALL@97c0d564 CALL@97c0d5a4 CALL@97c0d648 CALL@97c0d6ac CALL@9
_GetOpRegs	RESOLVED	3	CALL@97c0f0bc CALL@97c0f0f8 TAIL
_GetOrAddBlock	RESOLVED	3	ARG3 CALL@97c0ab24 CALL@97c0ab40
_GetRegisterTypeInfo	RESOLVED	5	ARG3 CALL@97c0b768 CALL@97c0b7b4 CALL@97c0b808 CALL@97c0b8d8
_HandlePragma	RESOLVED	4	CALL@97bae73c CALL@97bae764 CALL@97bae838 TAIL
_InterpreterLoadSource	RESOLVED	1	ARG3
_InterpreterPackPixel	RESOLVED	4	ARG3 CALL@97bccea8 CALL@97bccedc CALL@97bcd130
_InterpreterRasterOpMachine_Blending	RESOLVED	4	CALL@97bd6ed8 CALL@97bd709c CALL@97bd70c0 CALL@97bd70ec
_InterpreterTextureSamplerSampleTexel1DFromLevel	RESOLVED	3	ARG3 CALL@97bd4374 CALL@97bd450c
_InterpreterTextureSamplerSampleTexel2DFromLevel	RESOLVED	1	TAIL
_InterpreterTextureSamplerSampleTexel3DFromLevel	RESOLVED	1	TAIL
_InterpreterTextureSamplerWrapCoordinate	RESOLVED	1	ARG3
_InterpreterUnpackPixel	RESOLVED	4	ARG3 CALL@97bcd360 CALL@97bcd394 CALL@97bcd414
_InterpreterWriteFinalFragmentToBuffer	RESOLVED	3	CALL@97bd309c CALL@97bd30bc CALL@97bd31c8
_LinearizeFixOutputReads	RESOLVED	3	ARG3 CALL@97c07888 CALL@97c07ac0
_PPCConstantsAndScratchInitialise	RESOLVED	1	CALL@97be5b8c
_PPCRuntimeCompilerBuildTransferSwizzle	RESOLVED	1	ARG3
_PPCRuntimeCompilerCalculateIndirectAddress	RESOLVED	1	ARG3
_PPCRuntimeCompilerDirtyRegister	RESOLVED	1	ARG3
_PPCRuntimeCompilerDirtyRegistersContainingAttributes	RESOLVED	2	ARG3 CALL@97bd9c6c
_PPCRuntimeCompilerDirtyRegistersContainingParams	RESOLVED	2	ARG3 CALL@97bd9d80
_PPCRuntimeCompilerDirtyRegistersContainingTemps	RESOLVED	2	ARG3 CALL@97bd9cf4
_PPCRuntimeCompilerDirtyRegistersWithIndirectData	RESOLVED	2	ARG3 CALL@97bd9be4
_PPCRuntimeCompilerSaveRegisterToMemory	RESOLVED	4	ARG3 CALL@97bd9448 CALL@97bd9500 CALL@97bd9728
_PPCRuntimeCompilerSwizzleRegisterAV	RESOLVED	1	ARG3
_PPCRuntimeCompilerTestConditionRegisterAV	RESOLVED	7	ARG3 CALL@97bdb294 CALL@97bdb2c4 CALL@97bdb2f8 CALL@97bdb328 CALL@97bdb3a0 CALL@97bdb3e4
_PPCRuntimeCompilerWriteDestinationAV	RESOLVED	2	CALL@97bdb14c CALL@97bdb1cc
_PPCRuntimeCompilerWriteEpilogNO	RESOLVED	1	ARG3
_PPEmulatorVariableMaskFromSwizzle	RESOLVED	1	ARG3
_PPParserAddScope	RESOLVED	1	ARG3
_PPParserAttachString	RESOLVED	3	ARG3 CALL@97b7ceac CALL@97b7cf0c
_PPParserInherit	RESOLVED	1	ARG3
_PPParserScopeAddMacro	RESOLVED	1	ARG3
_PPStreamChunkGetStream	RESOLVED	1	ARG3
_PPStreamChunkListAddChunk	RESOLVED	1	ARG3
_PPStreamChunkListInsertChunkAfterChunk	RESOLVED	1	ARG3
_PPStreamChunkListRemoveChunkNoFree	RESOLVED	1	ARG3
_PPStreamRemoveLabelsAtOperationIndex	RESOLVED	2	ARG3 CALL@97bf1708
_PushScope	RESOLVED	1	ARG3
_RecordToken	RESOLVED	3	CALL@97b8a694 CALL@97b8a760 TAIL
_RegisterFree	RESOLVED	1	TAIL
_RegistersMerge	RESOLVED	2	CALL@97c0968c CALL@97c0969c
_RegistersReInterfere	RESOLVED	2	CALL@97c0988c CALL@97c098d4
_SetAtomValue	RESOLVED	1	ARG3
_UnrollConstantLoopSimple	RESOLVED	4	ARG3 CALL@97c104c8 CALL@97c104f8 CALL@97c1051c
_UpdateFunctionTable	RESOLVED	1	ARG3
__Unwind_RaiseException	RESOLVED	1	TAIL
handleDigit	RESOLVED	2	ARG3 CALL@97baf3f0
DeleteLinker	RESOLVED	2	ARG3 TAIL
DeleteCompiler	RESOLVED	2	ARG3 TAIL
yylex	INCIDENTAL	2	CALL@97bacc28 CONST
ParseSymbol__PopDirectIndex	RESOLVED	1	ARG3
ParseSymbol__TrimNameToBase	RESOLVED	1	ARG3
ParseSymbol__RemoveNameBackToChar	RESOLVED	1	ARG3
ParseSymbol__CatName	RESOLVED	3	ARG3 CALL@97bba988 CALL@97bba9cc
ParseSymbol__SetName	RESOLVED	3	CALL@97bbaa3c CALL@97bbaa4c CALL@97bbaa74
__ZN11ParseSymbolC4Ev	RESOLVED	1	ARG3
BindingTable__AddSingleUniformReference	RESOLVED	1	CALL@97bb131c
BindingTable__FindAttribRequestBinding	INCIDENTAL	2	CALL@97bb0a40 LOAD
ParseOperand__PopDirectIndex	RESOLVED	1	ARG3
__ZN12ParseOperandC4ERKS_	RESOLVED	3	ARG3 CALL@97bbb2a8 CALL@97bbb2e0
__ZN12TIntermTypedD0Ev	UNDECIDED	0	
__ZN12TIntermTypedD1Ev	UNDECIDED	0	
TIntermUnary__traverse	RESOLVED	3	CALL@97b97efc CALL@97b97f28 TAIL
__ZN12TIntermUnaryD0Ev	UNDECIDED	0	
__ZN12TIntermUnaryD1Ev	UNDECIDED	0	
__ZN13TInfoSinkBase6appendEPKc	RESOLVED	3	ARG3 CALL@97b8c8a8 TAIL
__ZN13TInfoSinkBase6appendERKSbIcSt11char_traitsIcE14pool_allocatorIcEE	RESOLVED	3	ARG3 CALL@97b8cb04 TAIL
__ZN13TInfoSinkBase6appendERKSs	RESOLVED	3	ARG3 CALL@97b8ca10 TAIL
__ZN13TInfoSinkBase6appendEic	RESOLVED	3	ARG3 CALL@97b8c95c TAIL
__ZN13TIntermBinaryD0Ev	UNDECIDED	0	
__ZN13TIntermBinaryD1Ev	UNDECIDED	0	
TIntermSymbol__traverse	RESOLVED	2	ARG3 TAIL
TIntermediate__remove	RESOLVED	1	TAIL
TParseContext__arrayErrorCheck	INCIDENTAL	1	CONST
TGenericLinker__FixOutputReads	RESOLVED	5	ARG3 CALL@97bb3e78 CALL@97bb3f74 CALL@97bb3f88 CALL@97bb4148
TGenericLinker__RemoveUnreachableFunctions	RESOLVED	4	ARG3 CALL@97bb342c CALL@97bb3474 CALL@97bb37a4
TGenericLinker__reset	RESOLVED	1	CALL@97bb8804
ParseSymbolTable__RemoveSymbol	RESOLVED	3	CALL@97bbdab8 CALL@97bbdb20 CALL@97bbdb84
ParseSymbolTable__FinishArrayAddition	RESOLVED	1	ARG3
ParseSymbolTable__AddSymbol	RESOLVED	1	ARG3
__ZN16TIntermSelectionD0Ev	UNDECIDED	0	
__ZN16TIntermSelectionD1Ev	UNDECIDED	0	
TPPStreamCompiler__FinishScalerSelect	RESOLVED	4	ARG3 CALL@97bc7c74 CALL@97bc7c90 CALL@97bc7cac
__ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandi	RESOLVED	7	ARG3 CALL@97bc7da8 CALL@97bc7f54 CALL@97bc7fb0 CALL@97bc7fcc CALL@97bc8088 CALL@97bc80e8
TPPStreamCompiler__removeOrphanedCompilerTemp	RESOLVED	5	ARG3 CALL@97bc8dbc CALL@97bc8e30 CALL@97bc8e4c CALL@97bc8eec
ParseFunctionStack__push	RESOLVED	1	CALL@97bc3bd0
TemporaryAllocator__releaseTemporary	RESOLVED	1	ARG3
__ZN20AddressTempAllocatorD4Ev	RESOLVED	1	TAIL
__ZN20TIntermConstantUnionD0Ev	UNDECIDED	0	
__ZN20TIntermConstantUnionD1Ev	UNDECIDED	0	
ConstantAllocationList__updateConstant	RESOLVED	1	ARG3
__ZN22ConstantAllocationListD4Ev	RESOLVED	1	TAIL
TType__setTypeName	UNDECIDED	0	
TType__setFieldName	UNDECIDED	0	
Binding__RemoveNameBackToChar	RESOLVED	1	ARG3
Binding__CatName	RESOLVED	3	ARG3 CALL@97bb011c CALL@97bb0160
__ZN7BindingC4Ev	RESOLVED	1	ARG3
__ZN7TSymbolC4ERKS_	RESOLVED	2	CALL@97ba2f60 CALL@97ba2f84
__ZN9TFunctionC4ERKS_RSt3mapIP7TVectorI9TTypeLineES6_St4lessIS6_ESaISt4pairIKS6_S6_EEE	RESOLVED	1	CALL@97ba337c
__ZN9TVariableD0Ev	UNDECIDED	0	
__ZN9TVariableD1Ev	UNDECIDED	0	
TAllocation__checkAllocList	RESOLVED	2	ARG3 CALL@97ba0454
TIntermTyped__getType	UNDECIDED	0	
TSymbolTable__dump	RESOLVED	2	ARG3 CALL@97ba2c6c
__ZNSbIcSt11char_traitsIcE14pool_allocatorIcEEC4ERKS3_mm	UNDECIDED	0	
std__string___M_leak_hard	RESOLVED	2	ARG3 CALL@97c13618
__ZNSs4_Rep10_M_disposeERKSaIcE	RESOLVED	2	ARG3 TAIL
__ZNSs4swapERSs	RESOLVED	1	CALL@97c158ac
__ZNSs6resizeEmc	RESOLVED	5	ARG3 CALL@97c1445c CALL@97c1447c CALL@97c14580 CALL@97c145c8
std__vector_TIntermNode__pool_allocator_TIntermNode______M_insert_aux	UNDECIDED	0	
std__vector_int_pool_allocator_int_____M_insert_aux	UNDECIDED	0	
std___Rb_tree_TVector_TTypeLine___std__pair_TVector_TTypeLine__const_TVector_TTypeLine____std___Select1st_std__pair_TVector_TTypeLine__const_TVector_TTypeLine_____std__less_TVector_TTypeLine____std__allocator_std__pair_TVector_TTypeLine__const_TVector_TTypeLine_______find	UNDECIDED	0	
std___Rb_tree_rebalance	UNDECIDED	0	
___cxa_free_exception	RESOLVED	1	TAIL
_clearFuncInfoList	RESOLVED	1	ARG3
_fde_split	RESOLVED	2	ARG3 CALL@97c1dc58
_frame_heapsort	RESOLVED	5	ARG3 CALL@97c1cbd4 CALL@97c1cc20 CALL@97c1ccdc CALL@97c1cd28
_glpUniformsToFloats	RESOLVED	2	ARG3 CALL@97c05b4c
_handleDigit_97bf0d2c	RESOLVED	2	ARG3 CALL@97bf0d64
_handleDigit_97c05b70	RESOLVED	2	ARG3 CALL@97c05ba8
_lAddByte	RESOLVED	2	ARG3 CALL@97b8a4dc
_lAddToTree	RESOLVED	3	ARG3 CALL@97b8a168 CALL@97b8a1b8
_live_image_destructor	RESOLVED	3	ARG3 CALL@97c1d5b0 CALL@97c1d5c8
_unlinkScope__body	RESOLVED	1	ARG3
_PPEmulatorInit	RESOLVED	1	TAIL
__Z16IdentifyBuiltIns11EShLanguageR12TSymbolTable	RESOLVED	2	CALL@97b8c544 CALL@97b8c5a0
TIntermConstantUnion__traverse	RESOLVED	2	ARG3 TAIL
__ZN9TVariableC4ERKS_RSt3mapIP7TVectorI9TTypeLineES6_St4lessIS6_ESaISt4pairIKS6_S6_EEE	RESOLVED	3	CALL@97ba3010 CALL@97ba30d8 CALL@97ba3148
__ZN7BindingC4ERKS_	RESOLVED	1	CALL@97baff80
Binding__SetName	RESOLVED	3	CALL@97bb01d0 CALL@97bb01e0 CALL@97bb0208
ParseSymbol__SetArrayPositionFromLastIndex	RESOLVED	1	CALL@97bba938
__ZN17TPPStreamCompilerD4Ev	RESOLVED	2	CALL@97bc99cc CALL@97bc99ec
_InterpreterRasterOpMachineCalculateBlendingFactors	RESOLVED	1	ARG3
_InterpreterRasterOpMachineUpdateStencilBuffer	RESOLVED	1	ARG3
_PPCRuntimeCompilerWriteDestinationNO	RESOLVED	2	CALL@97bdadec CALL@97bdaed0
_PPCConstantsAndScratchCreate	RESOLVED	1	CALL@97be56d8
_GetRegisterIndicies	RESOLVED	2	ARG6 CALL@97c08f34
_FlattenIf	RESOLVED	1	CALL@97c0c650
_UpdateScope	RESOLVED	1	ARG3
_UnrollConstantLoopsSimple	RESOLVED	1	CALL@97c102c8
__ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_PKcS4_	RESOLVED	1	CALL@97c15660
__ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_S2_S2_	RESOLVED	1	CALL@97c156c0
__ZNSs7replaceEN9__gnu_cxx17__normal_iteratorIPcSsEES2_NS0_IPKcSsEES5_	RESOLVED	1	CALL@97c15720
