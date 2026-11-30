# Round 7 naming agent V: joined names and refused splits

Every placeholder in the 61 functions of the V list is renamed. Nothing is left unnamed.

## Why some variables carry a joined name

The image gate (instruction sequences, data section, nm) refused web-level splits for the functions below: giving the webs of one Ghidra variable different names changed the declaration set and therefore GCC's register allocation or operand order (examples seen in the gate: `stwx r2,r9,r28` became `stwx r2,r28,r9`; `or r29,r6,r6` became `or r28,r5,r5`). Each such variable now has ONE name that lists every role it plays, in code order, and every role was checked against the code.

Functions with joined (whole-variable) names:
_gleSwitchToRenderer, _glePPLogParameters, _glCombinerParameterfvNV_Exec, _glGetPixelMapuiv_Exec, _gleBuildProjectionTransformFuncNO, _gleImagingScaleAndBias, _LFSParserParseRegisterInit, _glTexSubImage2D_Exec, _gleQuickOptimizeDisplayList, _gleVPRenderTriangleStrip_body, _glePPParse, _gleBuildVertexFuncNO, _gleFlushPrimitiveTCLRDirtyFunc, _gleCompileTCLVertexArray, _gleBuildProjectionTransformFuncAV.

Proposed source fix (not applied, needs a decision from the user): in these functions the original C most likely used a separate variable per role. Splitting them in the source would give the roles separate names, but the compiled code changes unless the new variables are declared in the exact positions that reproduce the same register assignment, which the gate would have to prove per function. Until then the joined names are the honest description.

## FUN_ functions

FUN_000087a8, FUN_000087b8, FUN_000087c8, FUN_000087d4 are entry points into the stfd f17..f31 ladder at 0x879c. They are renamed fprStoreLadder_from_f17 / _f21 / _f25 / _f28. The obvious saveFP_from_fNN names are dropped by link_corpus.py TOOLCHAIN_RE (`^(save|rest)(FP|GP|GPR|VR|F|G)\w*$`), which treats them as toolchain millicode and shifts the whole symbol table (gate V7_1). The millicode_names_deferred.txt file counts as corpus text, so it still holds the deferred saveFP_* names and was left untouched.

## Suspected corpus defects

None new. One tooling trap: TOOLCHAIN_RE silently drops any function whose name starts with save/rest followed by FP, GP, GPR, VR, F or G, instead of reporting a clash.
