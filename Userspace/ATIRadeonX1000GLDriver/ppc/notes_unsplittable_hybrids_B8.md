# Round 8 agent B: proposed source fixes (not applied: apply_names.py cannot reach them)

## 1. Stale Ghidra names inside comments (apply_names ignores comment text: strip_strings removes /* */ before the existence test, so a row for a name that is no longer a variable errors)
Each is compile-neutral comment text. Proposed replacement in brackets.
- part_001.c:778 _gldChoosePixelFormat: `auStack_c148` -> `scCallbackBlock` (the ilRewriteForTextureState buffer, row names_q04_a9.tsv:19)
- part_003.c:6362 (header comment of gld_emitImmediateVertexList; ph attributes it to gld_emitPrimitiveVertices): `in_r7` -> `passThroughArg5`, `in_r8` -> `staleArgR8`
- part_013.c:5341 ffvpEmitSphereMapCoord: `local_90..local_84` -> `tempA frame words 0x90..0x84 (the four-word swizzle part of tempA)`
- part_014.c:1607-1624 ffvpEmitClipPosition: `local_98-cluster` -> `clipTemp/wTemp cluster`; `param_5..param_8` -> `src0File,src0Index,src0Select,src0Negate`; `param_9..param_12` -> `src1File,src1Index,src1Select,src1Negate` (parameters of arbEmitRecord2Src_op01); `iVar15` -> `instr`
- part_018.c:1121 ilAssembleProgram: `auStack_c148` -> `scCallbackBlock`; part_018.c:1130 `auStack_9d1c` -> `tokenBuffer` (names of the ilRewriteForTextureState buffers, names_q04_a9.tsv:19,60)
- part_018.c:3500 ilRewriteForTextureState: `local_2c-cluster` -> `recordFieldPtr cluster`
- part_021.c:1499-1504 encodeProgram: now ifFlattenFlag/encoderState (renamed by row 01); comment text already follows
- part_037.c:1950 pass_ssa_build: `_memcpy(iVar2,iVar2+4,(iVar1-param_2)*4)` -> `_memcpy(dest,dest+4,(count-index)*4)` (Vector__removeAt locals)
- part_038.c:724 VRegPool__destroyEntries: already follows the rename
- part_041.c:1198,1204 RegAlloc__insertSpillCode: `uVar25` -> `vecArena` / `vec2Arena`
- part_044.c:11850 Scheduler__buildCoScheduleGroups: `local_68/local_64/local_60 ... &local_68` -> `groupWalkStackCapacity/groupWalkStackCount/groupWalkStackData ... &groupWalkStackCapacity`
- part_049.c:4482 R300SchedModel__legalizeInstruction: `local_88` -> `walkStackArena`

## 2. FUN_ names in the r8_B list are not functions
All 23 are the unprefixed link-label aliases of the form asm(".globl FUN_x"); asm(".set FUN_x, _RealName") (ph.py counts the two lines, hence *2). The body each aliases is already a named function:
- FUN_000e7cf0, _EntryBlock__insertInstruction
- FUN_0010da84, _HwLimits__vslot24_resetBindingTables
- FUN_0010dcb8, _HwLimits__vslot77_getBindingLimitsDefault
- FUN_0010dcc4, _HwLimits__vslot10_failNotSupported
- FUN_0010dd08, _HwLimits__vslot20_createInstWithOwner
- FUN_0010ddec, _KhanPs__vslot16_getConstant0xb5
- FUN_0010ddfc, _HwLimits__vslot8_failNotSupported
- FUN_0010de34, _HwLimits__vslot9_failNotSupported
- FUN_0010ed4c, _KhanPs__vslot87_assignInterpolatorBindings
- FUN_00127e48, _KhanPs__vslot21_appendRegisterBinding
- FUN_00127ecc, _KhanPs__vslot78_getLimit_0x20Or0x40
- FUN_001230e4, _ImmedConstBuffer__clone
- FUN_00123288, _VertexRegister__clone
- FUN_001240a8, _TempValue__clone
- FUN_001241fc, _ExportSlot__clone
- FUN_0012434c, _Resource__clone
- FUN_0012447c, _FixedValue__clone
- FUN_001d0000, _HwLimits__vslot7_initInterpolatorTypeDescriptor
- FUN_001d0070, _HwLimits__vslot40_initTypeDescriptorB
- FUN_001d014c, _HwLimits__vslot70_initExportValueTypeDescriptor
- FUN_001d0278, _IrAddFloat__vslot5_getValueKeyTransformLevel
- FUN_001d0e0c, _IrAddInt__vslot5_getValueKeyTransformLevel
apply_names.py (apply_funcs, ALIAS_G/ALIAS_S) deliberately keeps these labels under the stock name: they are link-level labels matching the raw stock symbol name, and the F1/F1x_C1 func rows already name the vtable slots (e.g. FUN_001230e4 -> ImmedConstBuffer__vslot2). Proposal: no source change; if the lead wants the labels spelled with the real names, the tool's alias exemption (and link_corpus label mapping) must change - not an agent-level rename.
