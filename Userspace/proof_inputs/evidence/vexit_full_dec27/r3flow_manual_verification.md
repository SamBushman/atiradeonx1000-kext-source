# Manual verification of r3flow/vexit_scan (Dec 27)

Tools: r3flow.py (no exception swallowing; unknown branch forms decoded from instruction bits), vexit_scan.py
(aborts with exit 2 if any ERROR is counted; asserts every row address lies in a code section; scans
__text + __textcoal_nt), r3flow_control.py (36 synthetic cases: read via mr/stw/cmpwi/base reg/addi/mtctr/stmw;
overwrite via li/mr/lwz/lmw; conditional one-arm read, both-arm overwrite, taken-arm read; near `b` then read/overwrite;
far `b` tail; bctr; conditional blr; second bl; invalid word; loop; scanner-level READ/NO-READ/CHAINED/tail-in/
NO-REFS/SLOT-ONLY/mixed). Output committed in r3flow_control_output.txt: 36 cases, 0 failures.
Re-running the full tools on the 1077 / class A (577) / 72 sets gave 0 errors and results identical to the
first r3flow run.

Independent manual check: manual_dump.py brute-forces EVERY aligned word of EVERY non-bss section for b/bl/bla
encodings targeting the row (not using the scanner's tables) and prints the caller window; I read each one.

READ rows (all 12 new class-A READ rows, each confirmed by reading disassembly):
- GA __SetDestination 0x1750: caller 0x25d4 `mr r30,r3`; 0x27a4 `or. r30,r3,r3`; 0x3fb4 `mr r28,r3` -> READ
- GLDriver IRInst__getDefiningField128 0x105c5c: 0x12c414 `add r27,r25,r3`; 0x146bb0 `cmpwi r3,0` -> READ
- VA ava_emit_us_vector_data 0x9980: 0x6d70 `subf r3,r30,r3`; 0x7434 `stwx r11,r3,r2`; 0x99e0 `mr r4,r3` -> READ
- glprog _GetChunkAllocationSize 0x97b825bc: `addi r28,r3,0xc` (both callers) -> READ
- glprog _PPStreamChunkListGetMaxIndex 0x97b82c3c: `addi r3,r3,1` -> READ
- glprog _PPCRasterOpMachineCalculateBlendingFactorsRTCAV 0x97be5304: `mr r30,r3`/`addi r30,r3,4` -> READ
- glprog _PPCRasterOpMachineUpdateStencilBufferRTCAV 0x97be54d0: `addi r4,r3,4`, `mr r4,r3` -> READ
- glprog _glpWriteSizeTypePrecision 0x97be5fe8: `stw r3,0x258(r1)`, `mr r8,r3` -> READ
- glprog _glpWriteSizeType 0x97be646c: `mr r30,r3` (all 9 callers) -> READ
- glprog _glpWriteTextureOperand_97be8478: `mr r30,r3` -> READ
- glprog _glpWriteSourceOperand_97bf30b8: `mr r30,r3` -> READ (201 callers)
- glprog _GetRegister 0x97c08f8c: `cmpwi cr7,r3,0`, `stw r3,-4(r29)` -> READ

Non-READ rows (10):
- D38 `_glClientActiveTexture_Exec` 0x4f0b0: no bl/b anywhere; one data word in __nl_symbol_ptr (0x113d20) -> SLOT-ONLY.
- D38 `_glDepthBoundsEXT_Exec` 0x62878: bl 0x627fc then `li r3,0x10; blr` (overwrite); `b` from CompExec 0x62998 (tail, CompExec slot-only); 1 data word -> inclusive.
- D38 `_glGetMinmaxParameteriv_Exec` 0x6ac28: only bl from `_glGetMinmaxParameterfv_Exec` 0x6acc8. Read the whole Fv function 0x6aca8-0x6ad0c: after the call it uses r0,r2,r29,r31,f0,f13; never reads or writes r3; `lmw r29` only reloads r29-r31; `blr` returns the leftover. Fv has no bl/b callers, one data word (0x113cf0) -> slot-only -> inclusive.
- D38 `_glCombinerParameterfNV_Exec` 0xb3054: bl 0xb45a4 then `li r3,8; blr` (overwrite); `b` from CompExec 0xb436c (slot-only) -> inclusive. 0xb3078 (old audit's "READ") is Exec+0x24: no b/bl targets it in stock.
- GLEngine `_gleBeginLineLoopRenderTCL` 0x3acbc: no bl/b, 1 data word -> SLOT-ONLY. Confirmed.
- GLEngine `_gleUpdateEvalData` 0x959c: bl 0x6ffc then `mr r3,r29` (overwrite) -> NO-READ. Confirmed.
- glprog `_op_le` 0x97b86c18: no bl/b, 1 data word in __const -> SLOT-ONLY. Confirmed.
- glprog `_FreeStringTable` 0x97b8552c: bl 0x97b8600c then `addi r3,r30,0xc` (overwrite) -> NO-READ. Confirmed.
- GLDriver `arbEmitRecord3Src_op04` 0x84940: no bl/b, 1 data word -> SLOT-ONLY. Confirmed.
- GLDriver `ffvpInitBuilderOutputSlots` 0x65610: bl 0x65790; read 45 instructions of both arms: first r3 use on every path is `mr r3,r27` (0x657e0) -> NO-READ. Confirmed.

Total 22 rows (12 READ + 10 non-READ): 22/22 agree with the scanner.
