# Head image set (built from branch tips, not a merge) - Dec 18 2026, installed copy: G5 ~/rung3/swap_head/head/ (previous set kept in head_dec15_old/)

| file | md5 | source image / commit |
|---|---|---|
| gleng_GLEngine | ea5fcb98939e5a1fb6f04c77a482ce71 | ~/rung3/gleng_final1/gleng_link/GLEngine_rebuilt (branch gleng-final1 tip 0fa1741a = convert-4args 8998cb83 + #349 6c78c0d6, both ancestors of the tip). REPRODUCED Dec 18: fresh build of exactly 0fa1741a (`IMG_TAG=0fa1741a sh Tools/userspace/build_gleng_image.sh`, log kept: ~/g5logs/g181/build_ge_0fa1741a.log, G5 ~/rung3/gleng_0fa1741a/build.log, rc 0, 0 COMPILE FAIL) gives md5 ea5fcb98939e5a1fb6f04c77a482ce71, 1820196 bytes, byte-identical to gleng_final1 |
| libGLProgrammability.dylib | d485e1f5bd846dce2abeface7363b7b2 | ~/rung3/us_d230ada0/glprog/ (install-name build, not sbs/); d230ada0 contains 2cd07dc7 and the _lAddToTree restoration, equal to the g324-fix-lAddToTree tip for Userspace/libGLProgrammability |
| gld_ATIRadeonX1000GLDriver | bb5744bd26f772082a7071faca75f7e5 | unchanged from the Dec 15 head set; no source change in Userspace/ATIRadeonX1000GLDriver since f7ee837f |
| ga_ATIRadeonX1000GA | 82bb02313825fcbdada4cb72bccb5d6c | same (equals the gl2 GA) |
| va_ATIRadeonX1000VADriver | 76ef8913c42097a402cbe7a4896743c3 | same |
| libGL.dylib | 6b3df3d64ef030118eefdd23db4f2a9d | same (equals gl2) |

Scripts (Tools/): swap_us3.sh (gl2|stock|head, six userspace files only, DRY=1), loaded_check.sh (installed set by md5 + mapped images of a pid), perf_gl_userspace_compare.sh + perf_three_way.py, soak_head_run.sh, gamefps/s4_loops.sh, kdp_armed_check.sh; Tests/g5_precheck.sh.
Dry runs done Dec 18 (no file replaced): `sudo env DRY=1 sh swap_us3.sh head|gl2|stock` all 6 md5 verified; `sudo env DRY=1 sh swap_head.sh head|gl2|stock` all dry ok; sh -n on every script. Installed now: gl2 (loaded_check SET=gl2).
G5 worktree for scripts: ~/rung3/src_g324 (detached at 5369f1a1 = origin/g324-fix-lAddToTree; ~/rung3/srchead is a non-git Oct 14 snapshot; the Test HD clone is untouched).

## Head candidate with #351 (Dec 18, not installed, not in any md5 list yet)
GLEngine ~/rung3/gleng_e444195c/gleng_link/GLEngine_rebuilt, md5 56f07a9f43d857a95bcfd6f62b4b2649, 1820196 bytes: branch fix-351-sibcall-frame e444195c (0fa1741a + _glReadPixels_Exec/_glDrawPixels_Exec prototypes without the 8 forwarded FPR params), rc 0, 0 COMPILE FAIL, log ~/g5logs/g181/build_ge_e444195c.log. The head set above stays ea5fcb98 until the build checklist and a differential pass.
Build #352 (fix-352-dead-fparams b82aadc8) is a SEPARATE image, gated as the coordinator said.
Build command used for all GLEngine images: `BUILD_JOBS=1 IMG_TAG=<sha8> sh Tools/userspace/build_gleng_image.sh G5 <evdir>` from a worktree at the branch tip (it ships the corpus to G5 ~/rung3/gleng_<tag>/gleng_link and runs build.sh there: gcc 4.0.1 on Tiger, PATH=/usr/local/opt/ld64/bin:$PATH, then fix_l_labels/fix_link_tree and codegen_gate.sh).

## Head candidate #352 (Dec 18, not installed; head above is unchanged until the gates pass)
GLEngine ~/rung3/gleng_11fe9981/gleng_link/GLEngine_rebuilt, md5 3b8fd50237597d654ac73577a2e6cf29, 1807716 bytes: branch fix-352-dead-fparams 11fe9981 (= #351 + dead trailing FPR params dropped from 231 prototypes + 401 call sites truncated + asm barrier in _glDrawPixels_NoopExec). rc 0, 0 COMPILE FAIL, 0 traps, nm -u identical to the earlier images. Log ~/g5logs/g181/build_ge_11fe9981.log.
Fork F's static check (Tests/userspace/ppc_incoming_arg_check.py STOCK IMAGE): 0 DEFECT (3918 judged vs a stock twin, 3 vs callers, 378 not judged); the #351-only image e444195c has 1 defect (_glDrawPixels_NoopExec); old head ea5fcb98 has 2 (_glReadPixels_Exec, _glDrawPixels_Exec) - F's report, not re-run by me.
Failed intermediate builds, kept as evidence: b82aadc8 (too many arguments), d45f7a9c (part_001 redeclaration), f70c330f (undeclared dropped-param names), 9b2501ba built but had the 1 defect.
Still to do before it may replace head: instruction-stream diff vs #351 (expect changes only at the dropped params), differential on the changed functions vs stock with controls (G5 CPU), the build checklist data_ptr_compare / ledger retarget.

## #352 set ready to swap in (Dec 18; NOT installed): G5 ~/rung3/swap_head/head352/ = head set with GLEngine 3b8fd502 (md5.txt there); `sudo env DRY=1 sh swap_us3.sh head352` verifies all 6 md5; loaded_check.sh knows set head352. swap_head.sh (boot-time) does not take head352 yet (mode list), add when #352 is promoted.
Instruction-stream diff (Tools/userspace/image_stream_diff.py; gleng_352/d_*.tsv; data addresses evaluated and compared BY SYMBOL+offset; see the Dec 18 refinement at the end of this file):
- ea5fcb98 -> #351 e444195c: 6 functions differ: _glReadPixels_Exec, _glDrawPixels_Exec (frame), _glDrawPixels_CompExec/_NoopExec, _glCopyConvolutionFilter1D/2D_Exec (call setup). Nothing else.
- #351 -> #352 11fe9981: 247 functions differ (223 FRAME, 13 SIZE, 11 STREAM) of 3,557; 3,310 identical. ea5fcb98 -> #352: 248 differ, 3,309 identical (list: gleng_352/changed_names.txt).
- Source cross-check (function bodies of the two source trees): every FRAME/SIZE function has a changed source body; 8 STREAM functions with unchanged source (_gleBuildCompileFunc{AV,NO,TCLAV,TCLNO}, _gleBuildInterpFunc, _gleBuildInterpolateFunc, _gleUpdateLightExponents, _gleUpdateLightRGBASums) differ only in an address displacement into data that my normaliser did not wildcard (layout, one operand each); not proved beyond that reading. 3 STREAM with changed source: _gleFeedbackLinesFunc_body, _gleSelectLinesFunc, _gleVPRenderLines (register-save range / allocation changes).
Ledgers retargeted to #352 (gleng_ledger_retarget.py, 0 rows dropped): plain27 2,654, ctx30 561, imp3 185; data_addrs for the new image; ledgers with only the 248 changed functions: plain27 86 rows, ctx30 117, imp3 6 (some functions appear in several ledgers; 56 changed functions are in none of the three). Run script Tools/userspace/gleng_head_rerun.sh TAG IMAGE LEDGERDIR [TRIALS] [changed|all] (stock-copy and rotated controls per ledger, H's recipes). G5 copies: ~/rung3/gleng_rerun_ledgers_11fe9981/.

### Refinement (Dec 18, after the coordinator's ruling): normaliser by SYMBOL, not by pattern
image_stream_diff.py now evaluates `lis`/`addis` (+ `bdnzl .+4; mflr` PIC bases) + load/store/addi displacements to the address they reach and compares SYMBOL+offset of that address in each image (jump tables inside the function: function-relative); a `lis` that defines a data base on another path is matched flow-insensitively (same register and immediate).
Results: ea5fcb98 -> #351: exactly the 6 expected functions (ReadPixels, DrawPixels, DrawPixels_CompExec/_NoopExec, CopyConvolutionFilter1D/2D) + `dyld_stub_binding_helper` (linker stub: a load of the __dyld word, layout) differ; 3,550 identical.
ea5fcb98 -> #352 11fe9981: 244 functions differ (223 frame size, 14 instruction count, 7 same length), 3,313 identical. The 7 same-length: _gleFeedbackLinesFunc_body, _gleSelectLinesFunc, _gleVPRenderLines (changed source; register-save range/allocation differ: real code changes); _glGetConvolutionParameteriv_Exec, _glGetTexParameterfv_Exec, _gleGenerateMipmapData (a data address resolves to a different NEAREST symbol in the two images: the data item may be the same, symbol coverage of local data differs - NOT explained exactly; they are in the rerun list); dyld_stub_binding_helper (linker stub). The earlier 8 'unchanged source' functions (_gleBuildCompileFunc*, _gleBuildInterpFunc, _gleBuildInterpolateFunc, _gleUpdateLight*) and the 5 `lis`-only ones (_gleVtxLightSpec*, _gleOptimizeDisplayList) are now exactly explained (the displacement addresses the same symbol+offset / the `lis` is the same data base) and no longer differ.
changed_names.txt = these 244; changed ledgers: plain27 85 rows, ctx30 113, imp3 1 (the earlier 248/86/117/6 counts were from the pattern-based normaliser).

## Head set head353 (Dec 18, fork G; NOT installed): head352 set with the NULL-test-restoring GLDriver (#353)
G5 ~/rung3/swap_head/head353/ (md5.txt there; `sudo env DRY=1 sh swap_us3.sh head353` verified all 6 md5; Tools/loaded_check.sh knows set head353).
| file | md5 | source |
|---|---|---|
| gld_ATIRadeonX1000GLDriver | 2f9b2c2f53797f3867244eb3243ccc31 | G5 ~/rung3/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed, 2,700,716 bytes; branch g324-nonull-flag (link_corpus.py de4baafd: every corpus compiled with -fno-delete-null-pointer-checks) built at e4ec8d07; rc 0, 0 COMPILE FAIL; no GLDriver source change since f7ee837f (git diff f7ee837f e4ec8d07 -- Userspace/ATIRadeonX1000GLDriver empty) |
| gleng_GLEngine | 3b8fd50237597d654ac73577a2e6cf29 | unchanged from head352 (NOT rebuilt with the flag; GLEngine flag audit/builds still open) |
| ga, va, libGL, libGLProgrammability | 82bb0231..., 76ef8913..., 6b3df3d6..., d485e1f5... | unchanged |
Instruction-stream diff bb5744bd -> 2f9b2c2f (Tools/userspace/image_stream_diff.py; list: Userspace/evidence_324/final_stage/h353/d_gld.tsv, changed_names.txt): 4,470 functions, 4,354 SAME, 116 differ (96 SIZE, 20 STREAM). 65 of the 116 first differ at a compare/or. (the restored NULL test); 51 differ elsewhere: deleting/ordinary dtors (frame and test), the larger functions where the test or the changed register allocation shifts the stream, and 20 STREAM functions with changed data-address displacements (Compiler__initStaticLocals, DominatorTree__compress/dfsNumber, IRInst__foldResultScaleIntoUsers, KhanVs__vslot88_assignOutputBindings, Program__packPsInputs ...). Closures on bb5744bd stand for the 4,354 SAME functions; the 116 need re-proof on this image.

## Head set head354 (Dec 18, fork G; NOT installed): head353 with the glprog guardBlockSize int-read fix (#355)
G5 ~/rung3/swap_head/head354/ (md5.txt there; `sudo env DRY=1 sh swap_us3.sh head354` verified all 6 md5; Tools/loaded_check.sh knows set head354).
| file | md5 | source |
|---|---|---|
| libGLProgrammability.dylib | 73fff23970f98358b659f74255c0c291 | G5 ~/rung3/us_b27c03f7/glprog/ (install-name build), 1,169,320 bytes; branch glprog-guardblocksize-int-head = d230ada0 (the head glprog, d485e1f5) + fix ca9b8581 (TPoolAllocator::allocate / TAllocation::checkAllocList read the zero words as int) |
| libGLProgrammability sbs image | e548fc14be7bbd536c97e0477bb6674a | G5 ~/rung3/us_b27c03f7/sbs/ (for the side-by-side differential; d230ada0's sbs is fbb8ab13...) |
| gld, gleng, ga, va, libGL | 2f9b2c2f..., 3b8fd502..., 82bb0231..., 76ef8913..., 6b3df3d6... | unchanged from head353 |
Instruction-stream diff d230ada0 -> b27c03f7 (Tools/userspace/image_stream_diff.py; h354/changed_names.txt, d_glp_sbs.tsv, d_glp_inst.tsv): sbs and install-name builds both 1930 functions, SAME 1921, FRAME 2 (`TPoolAllocator::allocate` 104 -> 92 insns, `TAllocation::checkAllocList` 40 -> 32; both now lwz, no lfs/fctiwz as in stock), STREAM 7 (`ParseAggregate`, `addConversion`, `arrayErrorCheck`, `samplerErrorCheck`, `executeInitializer`, `_eval`, `dyld_stub_binding_helper`: 1-9 instructions, a data displacement/label that moved because the text shrank 0x50). The 9 are the changed-function list for the glprog differential rerun.

## Head set head355b (Dec 19, fork G; installed only during the GLSL compile window, then gl2 restored)
G5 ~/rung3/swap_head/head355b/ (md5.txt there; `sudo env DRY=1 sh swap_us3.sh head355b` verified all 6). = head353 with glprog replaced by the head355b stock-install-name build.
| file | md5 | source |
|---|---|---|
| libGLProgrammability.dylib | 4c846a33a0710927481d24e640c4d227 | G5 ~/rung3/us_81e1eebe/glprog/ (install-name build; the sbs image 610e3a508efc411cb3bf34133e96f9ea in us_81e1eebe/sbs is for fuzz only) |
| gld_ATIRadeonX1000GLDriver | 2f9b2c2f53797f3867244eb3243ccc31 | ~/rung3/gld_nne4ec8d07/gld_link/ATIRadeonX1000GLDriver_renamed |
| gleng_GLEngine | 3b8fd50237597d654ac73577a2e6cf29 | ~/rung3/gleng_11fe9981/gleng_link/GLEngine_rebuilt |
| ga, va, libGL | 82bb02313825fcbdada4cb72bccb5d6c, 76ef8913c42097a402cbe7a4896743c3, 6b3df3d64ef030118eefdd23db4f2a9d | unchanged |
GLSL compile comparison stock vs head355b: Tests/userspace/glsl_cc/RESULT.md (172 snippets, 165 identical, 7 differences all classified, none a head defect).

## Catch-frame harness (Dec 19, fork G): Tests/userspace/catchframe/
cov17 (current, ~/rung3/g181_g1/fnfuzz_stubfn_cov17) md5 c6c4a6f9c687102ae0343ac3ede88107 (source fnfuzz_stubfn_cov17.c there; earlier md5s ee04cc8d... / 00adc05a... superseded); libcatchframe.dylib fe8b05461d15960553b6a31737830c79. Rule: catch-frame rows are compared on caught / covout / status / r3, NEVER on trace/digest/call counts across different images (shared eh object list order artifact, README). No pad credit until H ingests under that rule.

## HEAD SET = head358 (Dec 19; coordinator accepted #358; NOTHING installed or merged)
The head set is now `head358` (G5 ~/rung3/swap_head/head358): head355b with the GLDriver REPLACED: GLDriver 2f9b2c2f53797f3867244eb3243ccc31 -> 7b1e5f114ff913ba942d148336be875e (~/rung3/gld_f358/gld_link/ATIRadeonX1000GLDriver_renamed, branch fix-358-fpil-tempword, parent 04c0d05b on g324-nonull-flag). GA, VA, libGL, libGLProgrammability and GLEngine are unchanged from head355b. Stream diff vs 2f9b2c2f: 4,466/4,470 SAME; fragmentInstructionToIL is the only code change (h358/changed_names.txt). Proof, IL-stream compare, frame-local audit and the f358 rz ledgers: Userspace/evidence_324/final_stage/h358/ (README.md, rz/README.md).

## HEAD SET = head358 + glprog f711d882 (headt13, Dec 19, fork G; NOT installed, NOT merged)
Head set = head358 with libGLProgrammability replaced (#359: GLSL 1.20 implicit int->float in ?: operands and const initializers). Everything else is head358.
| file | md5 | notes |
|---|---|---|
| libGLProgrammability.dylib (install-name) | f711d8823e5db82e793c3c9ed48da5ed | G5 ~/rung3/us_5d71681c/glprog/ ; replaces 4c846a33 (head355b/358) |
| libGLProgrammability sbs image (FUZZ) | 778fba0b7a12c5748b502ca161d0124d | G5 ~/rung3/us_5d71681c/sbs/ ; built from the same commit; replaces sbs 610e3a50 |
| GLDriver / GLEngine / GA / VA / libGL | 7b1e5f11... / 3b8fd502... / 82bb0231... / 76ef8913... / 6b3df3d6... | unchanged vs head358 |
Source: branch t13-ternary-head = 81e1eebe + 5d71681c (part_005.c executeInitializer, part_006.c yyparse). Swap set ~/rung3/swap_head/headt13. Changed functions: Userspace/evidence_324/final_stage/t13/changed_names.txt (2 code, 4 data-displacement-only).

## HEAD SET = head358 + glprog 27b6c3ee (headf360, Dec 19, fork G; NOT installed, NOT merged): #360 loop count fix on top of headt13
| file | md5 | notes |
|---|---|---|
| libGLProgrammability.dylib (install-name) | 27b6c3ee9ba82223c561c412b927297c | G5 ~/rung3/us_e0512f27/glprog/ ; replaces f711d882 (headt13) |
| libGLProgrammability sbs image (FUZZ) | 5710ea15eb8df5cc1235a45971a3c75e | G5 ~/rung3/us_e0512f27/sbs/ ; replaces 778fba0b |
| GLDriver / GLEngine / GA / VA / libGL | unchanged vs head358 / headt13 | |
Source: branch fix-360-repify-float-arg = t13-ternary-head + e0512f27 (part_019.c _RepifyConstantLoopSimple). Swap set ~/rung3/swap_head/headf360. Changed functions (headt13 -> headf360): arith/changed_names_360.txt (1 code: _RepifyConstantLoopSimple; 4 data-displacement-only). Supersedes the headt13 entry above.

## HEAD SET = headf360 + frame-audit fixes (head3xx, Dec 19, fork G; NOT installed, NOT merged, NOT frozen)
Swap set ~/rung3/swap_head/head3xx (`sudo sh swap_us3.sh head3xx`; md5.txt there). Built from branch tips, not a merge.
| file | md5 | source |
|---|---|---|
| gld_ATIRadeonX1000GLDriver (FUZZ form = install form) | d8246b3102ebb16c37726293657d4f1c | branch gld-frame-audit-fixes 4d488007 (#371 fragmentTranslateDsl src1 slot, #373 vector arena word, #375 IRInst__setConstantOperand ghidra_home[9]); G5 ~/rung3/gld_4d488007/gld_link/ATIRadeonX1000GLDriver_renamed |
| gleng_GLEngine | d71a28736f9af2d5781ff883c2d99458 | branch gleng-lfs372 8471b91e (#372 _LFSParserParseOperation sources at op+0x14); G5 ~/rung3/gleng_8471b91e/gleng_link/GLEngine_rebuilt |
| libGLProgrammability.dylib (install-name) | 5062a1538434fcf1955aac678c7bd1af | branch fix-glprog-indirect-alloca af1d0d40 (on fix-360-repify-float-arg; #374 IndirectAddressHandler real alloca) |
| libGLProgrammability sbs image (FUZZ) | ee05ed02d2e002be020cf38140661ae1 | G5 ~/rung3/us_af1d0d40/sbs/ |
| GA / VA / libGL | 82bb0231... / 76ef8913... / 6b3df3d6... | unchanged |
Proofs (all stock vs rebuilt on G5): #374 indaddr extraOperandCount 0..40 stock 41/41, f360 crashes N>=20, fixed 41/41; #372 lfswin head3xx == stock, f360 differs; #373 Vector__removeAt arena word: stock constant x40, f360 37 + 2 stale + 1 garbage, head3xx constant x40; #371 26 fi specs stock vs d8246b31 0 differ (r6_209 was 100/100 on f358); #375 static (every ghidra_home function audited).
Combined window (swapwin30/31, gl2 restored+verified each time), head3xx vs headf360: exec corpus 172, arith 55, arith2 (fixed vs, runarith2v), arith3 62, arith3b 93, ffmatrix: IDENTICAL; arith4 81: row 20 d_tl_cube now equals stock (headf360 differed; fixed by the GLDriver change, proved with sets stock+one component), row 35 d_nio_inout_loop_acc differs in both heads vs stock (pre-existing, GLDriver, address-dependent output; new issue to be filed). Evidence: ~/rung3/glslcc/out/{swapwin30,31,32,33,34}.log.

## head3xx2 (Dec 19, not frozen) = head3xx + #376 GLDriver fix

| component | md5 | source / location |
|---|---|---|
| gld_ATIRadeonX1000GLDriver (FUZZ form = install form) | 1d4ef5500ce3bfe254c6c176d1e2b552 | branch gld-sched-selectnext-uninit-376 66207bf2 (#376: Scheduler__selectNextNode read uninitialised stackArgB8/BC instead of fr+48/fr+52); G5 ~/rung3/gld_66207bf2/gld_link/ATIRadeonX1000GLDriver_renamed; swap set ~/rung3/swap_head/head3xx2 |
| GLEngine | d71a28736f9af2d5781ff883c2d99458 | unchanged from head3xx (8471b91e) |
| libGLProgrammability (install) | 5062a1538434fcf1955aac678c7bd1af | unchanged (af1d0d40); sbs/fuzz ee05ed02d2e002be020cf38140661ae1 |
| GA / VA / libGL | unchanged | |

Stream diff vs head3xx GLDriver d8246b31: only Scheduler__selectNextNode changed (1648 -> 1652 insns); 15 functions differ by a 0x10 data-address displacement only (evidence_324/g376/d_gld_3xx2_vs_d8246b31.tsv). Proof: evidence_324/g376/PROOF.md. Window swapwin51 (full suite) vs head3xx: arith4 rows d_nio_inout_loop_acc and d_tl_two_textures now equal stock, all else identical; gl2 restored and verified.

## Head set head3xx3 (Dec 19, fork G; NOT installed, NOT merged) = head3xx2 + glprog #377
G5 `~/rung3/swap_head/head3xx3/` (md5.txt there; `sudo env DRY=1 sh swap_us3.sh head3xx3` verified all 6). GLDriver 1d4ef550, GLEngine d71a2873, GA, VA, libGL unchanged from head3xx2.
| image | md5 | source |
|---|---|---|
| libGLProgrammability.dylib (install-name) | d512ea8a47b7166e5078290e2d7cb0de | G5 ~/rung3/us_cc9e4c8d/glprog/; branch glprog-dynindex-struct-uniform-377 cc9e4c8d (= fix-glprog-indirect-alloca af1d0d40 + 1 commit); sbs/fuzz 06f3fcf65e59f022fa4ccbf00d0fbe6e |
Stream diff vs head3xx2 glprog 5062a153: 1 real change (`TIntermBinary::compileNode`, SIZE +28 insns: #377 error for s[i].m on an array of uniform structures), the rest displacement-only (nl_symbol_ptr/helperText +4 shifts from the new import). Proof (swapwin70): d_sa_float/vec3/nested/array_member/mat_member exact with member names, d_nio_expr_chain 128,191,64, d_sa_loop now a compile error (was reflect-nothing + unset storage). Root causes of the seven arith4 rows: evidence_324/arith7_root/README.md.

## Head set head3xx4 (Dec 19, fork G; NOT installed, NOT merged) = head3xx3 + glprog #379
G5 `~/rung3/swap_head/head3xx4/` (DRY-verified, 6 md5). Only libGLProgrammability changes: cc02624b4ffecd211007a251baea073b (install-name, G5 ~/rung3/us_97d5170e/glprog/; sbs/fuzz eb5673b60e5e788251bb47211a7a809d); branch glprog-uniform-struct-wholeuse-379 97d5170e (on glprog-dynindex-struct-uniform-377 cc9e4c8d). GLDriver 1d4ef550, GLEngine d71a2873, GA, VA, libGL unchanged.
Changed functions vs head3xx3 (d_glp_head3xx4_vs_head3xx3.tsv): `ParseSymbolTable::InsertSymbol` (FRAME, +12 insns: members of an inserted whole uniform structure get the uniform qualifier), `TPPStreamCompiler::assignOperands` (SIZE +20 insns: same for the child symbols it creates); the 20 STREAM rows are displacement-only.
Proof: swapwin81-84: d_sa_param 26,102,179 at all three fills (3 active uniforms); d_sa_elem_copy 26,51,77,102 (head3xx3: 0 uniforms, garbage); d_ml_transpose_120 153,255,0 (= expected sum of the rows of m; head3xx3 gave a varying garbage image); the 5 constant-index rows, d_nio_expr_chain 128,191,64 and d_sa_loop compile error unchanged; arith4 fill triple: no fill-sensitive row on head3xx4 (head3xx3 had d_sa_param).
