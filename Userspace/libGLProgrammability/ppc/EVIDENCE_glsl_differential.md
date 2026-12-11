# #181 - GLSL compiler differential widened (libGLProgrammability, stock vs rebuilt)

Stock = `/Library/ATIRadeonX1000-Rebuilt/stock/libGLProgrammability.dylib` (md5 7f9f4e4e29e7ec66dac4748872863b4b) in every run. Images are the side-by-side (sbs) builds of `Tools/userspace/build_glprog_image.sh` on the G5, built from this commit's corpus plus an empty build-tag commit:

| role | image | md5 |
|---|---|---|
| head (non-instrumented) | ~/rung3/us_310c336e/sbs/libGLProgrammability.dylib | fdf556bd716a4cfa0e9122af6fe13a22 |
| cov (`COVERAGE=1`) | ~/rung3/us_4bda09b0/sbs/libGLProgrammability.dylib | a7193d53b9e87214f19282a83c3e25d4 |
| control (#23/#26 = d1d95cb8/d9e9a761 reverted) | ~/rung3/us_7c3569da/sbs/libGLProgrammability.dylib | e5b78440d7a3688b6e884bf70ecd26dc |

Logs: `evidence_181/*.log` (per-run summaries), full outputs `~/rung3/g181/final_4bda09b0/` on the G5. Driver: `Tests/userspace/glprog_cov_suite.sh`. Built on origin/main 4288d758 (includes forks' #323/#256 corpus changes).

## Criterion 1 - glsl_test on the current tree
| run | shaders | identical | differ | crashed |
|---|---|---|---|---|
| control stock vs stock (new 79) | 79 | 79 | 0 | 0 |
| stock vs head, 141 | 141 | 136 | 5 | 0 |
| stock vs head, 403 | 403 | 216 | 187 | 0 |
| stock vs head, new 79 | 79 | 75 | 4 | 0 |
| stock vs control (#23/#26 reverted), 141 / 403 / new 79 | 141 / 403 / 79 | 141 / 403 / 77 | 0 / 0 / 2 | 0 |
| head vs cov, 141 / 403 / new 79 | | all identical | 0 | 0 |

All 196 differences (5+187+4) vanish with d1d95cb8/d9e9a761 reverted, except 2 new-shader ones (`qual_invariant`, `ty_array_unsized`) = deliberate backport behaviours #21 (invariant accepted) and #20 (`.length()` needs #version 120). They are the OpenGL 2.x backport's generated-ARB changes for user function calls (#23/#26). That the changed ARB programs are *equivalent* in execution beyond the q23/q26 probes is **not established** by this run. Known-bad control: the instrumented image before the fixes below crashed 3/141 and differed on the head-vs-cov run (flagged); the stock-vs-head differences show the harness flags real differences. The earlier v_longident.vert crash (stock overflows a 112-byte buffer in OutputSymbol; stock vs stock gives signal 11 vs 10) is nondeterministic in stock itself and did not occur in the final runs. GT_STACKFILL 0 vs 5a5a5a5a: 0 fill-dependent outputs.

## Criterion 4 - instrumented crash
Root cause: "register-luck" defects - C that returns r3 / forwards r4 only because nothing clobbers them at -O0; the `-finstrument-functions` hooks put the function address in r3. Not a hook-layout artefact. Fixed (all verified against the stock disassembly): 39 four-byte `blr` functions (`Tools/userspace/fix_identity_ret.py`), `TIntermConstantUnion::traverse`, `RemoveSymbol`, `RemoveConstantUnion`, `TIntermediate::copyConstUnion`, `TIntermSelection/Loop/Branch::indirectNode` (dropped pPStreamCompiler), `_CPPifdef`, `_macro_scan`, `ShAttributeBindingRequest`, `TGenericLinker::attributeBindingRequest`, `ShDestruct`. Result: instrumented image = non-instrumented on 141/141, 403/403, 79/79 and the linker-query API run (`GT_API=1`), 0 crashes (before: 3/141 crashed). Remaining class (402 candidates, 156 exported): #324.

fnfuzz on the instrumented image still differs where the class remains (rz 4: `_PPParserScopeAddMacro`, `_PPParserShutdown`, `_PPCRuntimeCompilerDirtyRegistersContainingTemps`, `_pow_10`; ctx 2: `___initialize_Cplusplus`, `_RegistersReInterfere`; imp 10 = the std::string/TInfoSinkBase set that also differs on unmodified HEAD). 4 of the 6 are in `r3_live_ret_candidates.tsv`; `_pow_10` returns a double (ledger compares a dead r3) and `_PPParserShutdown` returns its callee's result - cause not established. Non-instrumented parity: see "fnfuzz" below.

## Criterion 3 - GLSL 1.10 feature areas
`Tests/userspace/glsl110/` (79 shaders, README lists the areas): preprocessor (every `#if` operator, numbers, `#line`, `__LINE__/__FILE__/__VERSION__`, `#elif` chains, function-like macros, `#pragma`, `#extension`, `#error`, `#version`, reserved names, unbalanced directives, `defined`, division by zero), matrices, swizzle assignment, structs, arrays and errors, int/bool operators, loops/branches/discard, overloads / parameter qualifiers / recursion / missing return, constructor forms and errors, every built-in family, vertex and fragment built-in variables, qualifiers, precision, reserved words, lexer literals/operators, constant folding, sampler/void misuse, error recovery, limits. Four variants (A parse, B tree+codegen, C codegen, D codegen+link): stock vs head 75/79 identical (4 = #23/#26: fn_params, fn_recursion_mutual; #21: qual_invariant; #20: ty_array_unsized); control 77/79; head vs cov 79/79.

## Criterion 2 - the "310 no static blocker" functions
The old table counted tiny thunks and mis-mapped ~500 C++/FUN_ names as "not a C function"; `test_coverage.py` now maps stock addresses via the link-tree headers. Regenerated (`test_coverage.tsv`): C functions entered 1405, not entered 389, asm/toolchain/not instrumented 251 (instrumented suite: glprog_test, interp_emulator, interp_noise, fnfuzz rz/plain/ctx/imp, glsl 141+403+79 with GT_API link queries). Every not-entered function has a class and reason in `coverage_unreached.tsv` (generated by `Tools/userspace/unreached_gen.py` from the stock call graph): 246 tiny (<=48 bytes: 124 ctor/dtor alias entries, 114 accessors/thunks, 8 unwinder getters), 98 with a static blocker (import call / indirect call / atomics), 17 with no direct caller in the image, 7 with direct callers whose guard no input made true, 8 std:: template instances, 5 flex entries, 5 private-libstdc++ runtime, 3 dump helpers. Total 389. **"No direct caller" and "path not driven" are reasons for not having been entered, not proofs that a shader or the exported API cannot reach them - not established** (e.g. `TParseContext::parseMatrixFields`, `TType::copyType`). 

## fnfuzz on the non-instrumented head image (310c336e), retargeted ledgers, `evidence_181/fnfuzz_head_*.txt`
rz: 500 functions, 6000 trials, 0 differ PASS. plain: 471 functions, 5652 trials, 0 differ PASS. imp: 298 functions, 11 differ - the same 11 (std::string / TInfoSinkBase / `_PPCConstantsAndScratchInitialise`) that differ on unmodified main before this work (us_5866d118); `_M_destroy` is STOCK_DEAD_ARG_LOAD in EVIDENCE_trace_diff.md, the others are not re-analysed here. ctx ledger run only on the instrumented image (2 differ, see above).
