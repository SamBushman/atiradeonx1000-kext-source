# #324 per-exit mutant evidence (MUT3 image us_25f8507c, never pushed; sbs md5 6ecd10ba48ec880a7ff07d8ce2ee9f11)

Method: MUT3 = branch g324-mut3 (commit 25f8507c, local only) = the final-image sources 119bd566 with every `return X;` of the 74 multi-exit functions that have a return expression changed to `return (T)(X) + (g324_mut == ID);` (T = int/float/double), 121 return sites, one unique ID per site (map: `perexit_map.json`). `g324_mut` is a global set from the environment variable `G324_MUT` by a constructor (checked: unset -> `_GetOpRegs` 0 differ in 300 trials; ID 111 and 112 each differ). Each (ID, corpus) job = one ledger row, `G324_MUT=ID`, 300 trials, stock twice + mutant; 181 jobs over plain/rz/ctx/imp, all completed (`out12_perexit/res_0.tsv`, `res_1.tsv`; jobs interrupted by the 20:50 G5 power loss were rerun from scratch).

Reading: an ID is *observed* when the mutant differs from stock on some trial in at least one corpus (the exit is reached, with its r3 compared). A function whose IDs are all observed AND whose final image passed F13 in every corpus (evidence file EVIDENCE_324_F13_f2_table.md) is class A for that function. A function with unobserved IDs stays class B (static exit analysis: all exit sources enumerated, no unfollowed bctr) - the unobserved exits are not shown by the mutant. Reasons an ID can be unobserved: the trials never reach that return, or the ledger row's return type is `v` (r3 ignored), or the function is uninformative in the harness.

| function | exit IDs | observed (ID: corpora differing) | unobserved IDs | exit sources enumerated | class |
|---|---|---|---|---|---|
| _PPParserAttachString | 1 | 1: imp/ctx | - | Y (3 sources) | A |
| _lAddToTree | 2,3,4,5 | 5: imp/ctx | 2,3,4 | Y (3 sources) | B (static sound) |
| _lAddByte | 6 | 6: rz | - | Y (2 sources) | A |
| _RecordToken | 7,8,9,10 | 8: imp/ctx; 9: imp/ctx | 7,10 | Y (3 sources) | B (static sound) |
| __Z16IdentifyBuiltIns11EShLanguageR12TSymbolTable | 11,12 | - | 11,12 | Y (2 sources) | B (static sound) |
| __ZN13TInfoSinkBase6appendEPKc | 13,14 | 13: imp/ctx; 14: imp/ctx | - | Y (3 sources) | A |
| __ZN13TInfoSinkBase6appendEic | 15,16 | 15: imp/ctx; 16: imp/ctx | - | Y (3 sources) | A |
| __ZN13TInfoSinkBase6appendERKSs | 17,18 | 17: imp/ctx; 18: imp/ctx | - | Y (3 sources) | A |
| __ZN13TInfoSinkBase6appendERKSbIcSt11char_traitsIcE14pool_allocatorIcEE | 19,20 | 19: imp/ctx; 20: imp/ctx | - | Y (3 sources) | A |
| TIntermSymbol__traverse | 21,22 | 21: rz | 22 | Y (2 sources) | B (static sound) |
| TIntermConstantUnion__traverse | 23,24 | 23: ctx/rz | 24 | Y (2 sources) | B (static sound) |
| TIntermUnary__traverse | 25,26 | - | 25,26 | Y (3 sources) | B (static sound) |
| TAllocation__checkAllocList | 27 | 27: rz | - | Y (2 sources) | A |
| TSymbolTable__dump | 28 | 28: imp | - | Y (2 sources) | A |
| __ZN7TSymbolC4ERKS_ | 29 | - | 29 | Y (2 sources) | B (static sound) |
| __ZN9TVariableC4ERKS_RSt3mapIP7TVectorI9TTypeLineES6_St4lessIS6_ESaISt4pairIKS6_S6_EEE | 30,31,32 | - | 30,31,32 | Y (3 sources) | B (static sound) |
| yylex | 33,34 | - | 33,34 | incidental r3 (stock value not a call/arg source; function not edited for r3) | not an r3 edit of mine (yylex returns a token; FindAttrib is F's, untouched); no ledger row |
| _HandlePragma | 35,36,37,38 | 36: rz/plain | 35,37,38 | Y (4 sources) | B (static sound) |
| handleDigit | 39 | 39: rz | - | Y (2 sources) | A |
| Binding__CatName | 40 | 40: ctx/imp | - | Y (3 sources) | A |
| Binding__SetName | 41 | 41: ctx/imp | - | Y (3 sources) | A |
| BindingTable__FindAttribRequestBinding | 42 | - | 42 | incidental r3 (stock value not a call/arg source; function not edited for r3) | not an r3 edit of mine (yylex returns a token; FindAttrib is F's, untouched); no ledger row |
| DeleteLinker | 43,44 | - | 43,44 | Y (2 sources) | B (static sound) |
| TGenericLinker__RemoveUnreachableFunctions | 45 | 45: imp | - | Y (4 sources) | A |
| TGenericLinker__FixOutputReads | 46 | 46: imp | - | Y (5 sources) | A |
| ParseSymbol__CatName | 47 | 47: ctx/imp | - | Y (3 sources) | A |
| ParseSymbol__SetName | 48 | 48: ctx/imp | - | Y (3 sources) | A |
| __ZN12ParseOperandC4ERKS_ | 49 | 49: plain/rz | - | Y (3 sources) | A |
| ParseSymbolTable__RemoveSymbol | 50,51 | 50: rz | 51 | Y (3 sources) | B (static sound) |
| TPPStreamCompiler__FinishScalerSelect | 52 | 52: imp | - | Y (4 sources) | A |
| __ZN17TPPStreamCompiler22IndirectAddressHandlerEPP12ParseOperandi | 53,54 | 53: imp | 54 | Y (7 sources) | B (static sound) |
| TPPStreamCompiler__removeOrphanedCompilerTemp | 55,56,57,58,59 | - | 55,56,57,58,59 | Y (5 sources) | B (static sound) |
| __ZN17TPPStreamCompilerD4Ev | 60 | - | 60 | Y (2 sources) | B (static sound) |
| DeleteCompiler | 61,62 | - | 61,62 | Y (2 sources) | B (static sound) |
| _InterpreterPackPixel | 63,64 | 63: imp; 64: imp | - | Y (4 sources) | A |
| _InterpreterUnpackPixel | 65,66 | 65: imp; 66: imp | - | Y (4 sources) | A |
| _InterpreterWriteFinalFragmentToBuffer | 67,68,69 | 67: imp; 68: imp; 69: imp/ctx | - | Y (3 sources) | A |
| _InterpreterTextureSamplerSampleTexel1DFromLevel | 70,71,72,73 | - | 70,71,72,73 | Y (3 sources) | B (static sound) |
| _InterpreterRasterOpMachine_Blending | 74 | 74: imp | - | Y (4 sources) | A |
| _PPCRuntimeCompilerSaveRegisterToMemory | 75,76,77,78,79,80 | 75: imp; 76: imp | 77,78,79,80 | Y (4 sources) | B (static sound) |
| _PPCRuntimeCompilerDirtyRegistersWithIndirectData | 81 | 81: plain/rz | - | Y (2 sources) | A |
| _PPCRuntimeCompilerDirtyRegistersContainingAttributes | 82 | 82: plain/rz | - | Y (2 sources) | A |
| _PPCRuntimeCompilerDirtyRegistersContainingTemps | 83 | 83: plain/rz | - | Y (2 sources) | A |
| _PPCRuntimeCompilerDirtyRegistersContainingParams | 84 | 84: plain/rz | - | Y (2 sources) | A |
| _PPCRuntimeCompilerWriteDestinationNO | 85 | 85: rz | - | Y (2 sources) | A |
| _PPCRuntimeCompilerWriteDestinationAV | 86 | - | 86 | Y (2 sources) | B (static sound) |
| _PPCRuntimeCompilerTestConditionRegisterAV | 87,88 | 87: rz; 88: rz/plain | - | Y (7 sources) | A |
| _handleDigit_97bf0d2c | 89 | 89: rz/plain | - | Y (2 sources) | A |
| _PPStreamRemoveLabelsAtOperationIndex | 90 | 90: rz/plain | - | Y (2 sources) | A |
| _glpUniformsToFloats | 91 | 91: rz/plain | - | Y (2 sources) | A |
| _handleDigit_97c05b70 | 92 | 92: rz/plain | - | Y (2 sources) | A |
| _AddToAvailableCopyTable | 93,94 | 93: imp/ctx; 94: imp/ctx | - | Y (3 sources) | A |
| _CheckRemoveAvailableCopyTable | 95 | 95: rz/plain | - | Y (6 sources) | A |
| _LinearizeFixOutputReads | 96 | - | 96 | Y (3 sources) | B (static sound) |
| _GetRegisterIndicies | 97 | 97: plain/rz | - | Y (2 sources) | A |
| _BuildGenKill | 98 | 98: ctx/imp | - | Y (5 sources) | A |
| _BuildLiveOut | 99 | 99: ctx/imp | - | Y (2 sources) | A |
| _BuildInterferenceSets | 100 | 100: ctx/imp | - | Y (2 sources) | A |
| _RegistersMerge | 101,102 | - | 101,102 | Y (2 sources) | B (static sound) |
| _DeadCodeEliminationSimple | 103 | 103: imp | - | Y (2 sources) | A |
| _RegistersReInterfere | 104 | 104: imp/ctx | - | Y (2 sources) | A |
| _GetOrAddBlock | 105 | 105: imp/ctx | - | Y (3 sources) | A |
| _Blockify | 106,107 | - | 106,107 | Y (5 sources) | B (static sound) |
| _GetRegisterTypeInfo | 108 | 108: imp | - | Y (5 sources) | A |
| _ClearDestedOpRegisters | 109 | 109: ctx/imp | - | Y (4 sources) | A |
| _ClearRegisterState | 110 | 110: ctx/imp | - | Y (2 sources) | A |
| _GetOpRegs | 111,112 | 111: plain/rz; 112: plain/rz | - | Y (3 sources) | A |
| _UnrollConstantLoopSimple | 113 | 113: imp | - | Y (4 sources) | A |
| __ZNSs4_Rep10_M_disposeERKSaIcE | 114,115 | - | 114,115 | Y (2 sources) | B (static sound); no ledger row |
| std__string___M_leak_hard | 116 | - | 116 | Y (2 sources) | B (static sound); no ledger row |
| __ZNSs6resizeEmc | 117 | 117: imp/ctx | - | Y (5 sources) | A |
| _frame_heapsort | 118,119 | 118: ctx | 119 | Y (5 sources) | B (static sound) |
| _live_image_destructor | 120 | 120: imp/ctx | - | Y (3 sources) | A |
| _fde_split | 121 | - | 121 | Y (2 sources) | B (static sound) |

Totals: 47 functions class A (every exit ID observed), 25 class B, 2 not mine (yylex, FindAttrib). Reverted to open (stock r3 luck written in the commit message): _AddOpToJumpTable (arms end in ARG3, a call result or a loaded word: unsound static source set) and _EmulateOp (71 arm targets x 37 call sources, tail calls shared: not expressible frame-neutrally); both are void in the source so they have no return site to mutate. Rowless functions (no F13 ledger row, hence no job): BindingTable::FindAttribRequestBinding, std::string::_Rep::_M_dispose, _M_leak_hard, yylex; class B by static analysis only.

