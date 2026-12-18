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
Instruction-stream diff (Tools/userspace/image_stream_diff.py; gleng_352/d_*.tsv; bl/b targets by symbol, PIC data displacements and constant-pool offsets normalised):
- ea5fcb98 -> #351 e444195c: 6 functions differ: _glReadPixels_Exec, _glDrawPixels_Exec (frame), _glDrawPixels_CompExec/_NoopExec, _glCopyConvolutionFilter1D/2D_Exec (call setup). Nothing else.
- #351 -> #352 11fe9981: 247 functions differ (223 FRAME, 13 SIZE, 11 STREAM) of 3,557; 3,310 identical. 231 of the 247... (see below). ea5fcb98 -> #352: 248 differ, 3,309 identical (list: gleng_352/changed_names.txt).
- Source cross-check (function bodies of the two source trees): every FRAME/SIZE function has a changed source body; 8 STREAM functions with unchanged source (_gleBuildCompileFunc{AV,NO,TCLAV,TCLNO}, _gleBuildInterpFunc, _gleBuildInterpolateFunc, _gleUpdateLightExponents, _gleUpdateLightRGBASums) differ only in an address displacement into data that my normaliser did not wildcard (layout, one operand each); not proved beyond that reading. 3 STREAM with changed source: _gleFeedbackLinesFunc_body, _gleSelectLinesFunc, _gleVPRenderLines (register-save range / allocation changes).
Ledgers retargeted to #352 (gleng_ledger_retarget.py, 0 rows dropped): plain27 2,654, ctx30 561, imp3 185; data_addrs for the new image; ledgers with only the 248 changed functions: plain27 86 rows, ctx30 117, imp3 6 (some functions appear in several ledgers; 56 changed functions are in none of the three). Run script Tools/userspace/gleng_head_rerun.sh TAG IMAGE LEDGERDIR [TRIALS] [changed|all] (stock-copy and rotated controls per ledger, H's recipes). G5 copies: ~/rung3/gleng_rerun_ledgers_11fe9981/.
