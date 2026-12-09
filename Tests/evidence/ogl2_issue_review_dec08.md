# tiger-opengl2-backport: review of all open issues, Dec 8 2026 (after the final install)

Stack under test: the installed Tiger HD system (swap.sh gl2: GLDriver 7f46a1e3, GA 82bb0231, VA 8d5b7636, libGL 6b3df3d6, libGLProgrammability fa829eab, GLEngine 73c166e8,
stock kext 9c7a9fff). `glGetString`: GL_VERSION `2.1 ATI-1.4.19`, GLSL `1.20`, 88 extensions (`dec08_review/gl_extensions_installed.txt`).

## #2 kext vs userspace: answer (b)
Both changed. Tiger 516,088 / Leopard 628,056 byte PPC kext slices, 1,150 common symbols, 53 only Tiger, 205 only Leopard (symbol comparison of Dec 7, #2 comment); the userspace
GLDriver/GLEngine/libGLProgrammability differ as well (#2 comments of Sep 13/14).

## #3 capability matrix, final state (GL 2.0 / 2.1 / GLSL 1.20 against Tiger 10.4.11 X1900; "now" = installed stack)
| item | Tiger stock | now | evidence |
|---|---|---|---|
| ARB shader objects, GLSL 1.10, core shader entry points | present | present | #7, GL suite |
| `#version 120` | rejected | accepted (multi-version table) | #12, ogl2_glsl_dec07.md |
| nested `#if/#ifdef` in skipped regions | bug | fixed | #10 |
| `matN(matM)` | rejected | works | #13 |
| implicit int -> float | rejected under 120 | works | #20 |
| `invariant` / `centroid` | syntax error | works (also on non-square matrix varyings) | #21, ogl2_nonsquare_dec08.md |
| `transpose`/`outerProduct`/`matrixCompMult` (square, non-square) | absent | works | #22, #15 |
| array constructors, initialisers, `length()` | absent | works (initialiser forms; expression-position constructors not covered) | #20, ogl2_glsl_dec07.md |
| non-square matrices (`matCxR`: operators, constructors, indexing, dynamic-index writes, uniforms/varyings/attributes, `glUniformMatrix2x3fv` family, glGetActiveUniform) | absent | works; no `gl_*` built-in non-square matrices; non-constant component index `m[i][j]=s` not covered | #15, #24 |
| `gl_PointCoord` | unknown identifier | works | #14, ogl2_pointcoord_dec08.md |
| MRT `ARB_draw_buffers` / `glDrawBuffers` | absent | works (4 targets after the `_glDrawBuffersARB_Exec` fix) | #8 |
| NPOT `GL_TEXTURE_2D` (REPEAT, MIRRORED_REPEAT, mipmaps, CLAMP*, CLAMP_TO_BORDER) | rejected | works in hardware; MIRROR_CLAMP* modes (ATI_texture_mirror_once, not core) use the software fallback | #9, ogl2_npot_dec08.md, `dec08_review/npot_border_probe_installed.txt` |
| sRGB textures (`EXT_texture_sRGB`, 0x8C40-4B) | absent | works | #16, ogl2_srgb_trace_dec08.md |
| `GL_EXTENSIONS` advertisement | no NPOT/MRT/sRGB | advertised (caps words 0xffb7ffff.., idx 19/22/0x4f) | #19 |
| `GL_VERSION` / `GL_SHADING_LANGUAGE_VERSION` | 1.5 / 1.10 | 2.1 / 1.20 | #17, #18, ogl2_version_strings_dec08.md |
| dynamic array indexing | stock bugs (black next draw; last element via parameter) | unchanged stock defects | #23 |

## #5 transplant of Leopard binaries: no-go (measured)
`dec08_review/leopard_load_test.txt`: libGLProgrammability needs `_chmod$UNIX2003` (not in Tiger libSystem), GLDriver needs `_IOConnectCallMethod` (not in Tiger IOKit), GLEngine
needs a Leopard-only libGLProgrammability symbol; only libGL loads. Together with #2 (b) the kernel interface also differs, so no Leopard binary can run on Tiger.

## Defect found while checking the installed system (rebuilt dylibs unlinkable by Tiger's own ld)
`gcc -framework OpenGL` on the installed stack failed: "libGL.dylib load command 7 unknown cmd field". ld64 adds LC_UUID and LC_SEGMENT_SPLIT_INFO (0x1e) to dylibs by default. Fix:
`-Wl,-no_uuid -Wl,-macosx_version_min,10.4` for dylibs in `Tools/userspace/link_corpus.py`. Result: load commands equal the stock set (LC_SEGMENT x3, ID_DYLIB, SYMTAB, DYSYMTAB,
LOAD_DYLIB); a program linked with the stock ld in a clean environment against the installed libGL runs and reports 2.1. Regression: GL suite npot46 (redirect) and npot47 (installed) = 84
programs, 2 known non-zero exits, outputs equal to npot44/npot45 except pbo/vertexblend addresses; glsl_probe 227 results unchanged. Reinstalled (`swap.sh gl2`), no reboot needed.

## #23 (dynamic array indexing), Dec 8 late: defect 2 fixed, defect 1 open
* Defect 2 ("array indexed by a function parameter returns the last element") is not about arrays: `float h(int i){...}` called three times in ONE expression (`vec4(h(0), h(1), h(2), 1.0)`)
  returns the last call's value for all three (`q23-k-generic-param`, `q23-l`, `q23-m`, `q23-n` probes; separate statements are correct). Cause in libGLProgrammability
  (`TIntermAggregate::compileNode`, call case): the caller gets the callee's one named return-value operand (`TPPStreamCompiler::newReturnValue`), shared by every call of the function.
* Fix (part_011.c): copy it into a fresh temporary (`newTemporary` + `assignOperands`) right after the call. Array cases now pass on the installed system: `ctl-global-arr-fn-110`, `ctl-local-arr-fn-110`,
  `arr-const-global-120`, `q23-l/m/n` (64,128,191). Full glsl_probe (249 results): no other row changed except those; GL suite `npot48` identical to `npot46`. Installed (libGLProgrammability f780af6e).
* Not fixed: non-array functions with a parameter, called more than once in one expression, still return wrong values (`q23-k3/k4`, `q23-p1..p4`: the results shift by one call, not "last for all": the parameter
  slot is shared too). `#pragma optimize(off)` does not change it. Not established whether the front end (parameter copy-in) or the driver's scheduler/inliner is responsible.
* Defect 1 ("first draw after a dynamically indexed program is black") unchanged (`ctl-after-dyn-110`, `warmup-after-dyn-index`); it now also lands on `ctl-global-arr-direct-110` in the full probe order because the
  preceding `ctl-global-arr-fn` programs really use relative addressing now. The GLDriver scheduler has address-register handling (`Scheduler__tryReuseAddressRegister`, `splitAddressRegisterUses`); not traced.


## #26 (calls with parameters in one expression) and #23 defect 1, Dec 8 night
### #26 root cause and fix
* `GL2_DUMP_PP=1` (new diagnostic in `_ShLink`, writes the linked PP stream to stderr; `Tests/gl/glsl_dump.c` drives it) for
  `float h(float x){...}  vec4(h(0.0), h(1.0), h(2.0), 1.0)` showed the call sequence was correct (`MOV param; CAL; MOV copy,ret ...`) but the
  caller's result copies were `tmp2`/`tmp3` and the callee body (`label_0`) also used `tmp2`/`tmp3` as its internal temporaries
  (`MUL tmp2..; ADD tmp3..`). The PP stream has no per-function register scope; `TemporaryAllocator` releases a callee's slots at the end of its body and hands the
  same numbers to the caller. Every later call overwrote the earlier copies (observed 128,191,191 = the values of the later calls).
* Fix: `gl2TempFloor[class]` / `gl2TempHigh[class]` in `TemporaryAllocator__getTemporary` (part_010.c): when a function body finishes (`gl2_tempFloorRaise` before
  `ParseFunctionStack__pop`), later allocations of that type start above every slot used so far. Reset per compile with `gl2_tempReset`.
* Result: q23-k3/k4/p1-p4 now correct; the three rows that returned run-to-run garbage (`trx-c2`, `trv-B-locals`, `trv-C-swz`, noted earlier as the stock
  `return StructCtor` miscompile) are correct too (same root cause: caller temps aliasing callee temps). Full glsl_probe 249 results: only those rows changed; GL suite `npot49` identical to `npot48`.
  Installed: libGLProgrammability b2dff2c0.

### #23 defect 1 (black draw after a dynamically indexed array program): characterised, root cause not found
Front end output (GL2_DUMP_PP) for the dyn program: `ADDRESS adr0; ... ARL adr0.x, tmp5.x; MOV res0.x, tmp0[adr0.x].x` (relative addressing of a TEMP array).
Trigger (reproduced with `Tests/gl/dyn_black_probe.c`, rebuilt GLDriver; stock reproduces it per the earlier control):
1. a fragment program with a local array indexed by a run-time value has drawn (a const-index array, a long 250-op program, if/else, a dynamic-bound loop do NOT trigger);
2. `glUseProgram(P2)` with any other program;
3. `glClear(GL_COLOR_BUFFER_BIT)` (full-surface, unscissored) while P2 is bound;
4. draw with P2 and NO state change in between  ->  nothing is drawn (clear colour read back) for every draw of P2 until P2 is unbound/rebound after a state change.
Does not trigger when: `glClear` is before `glUseProgram`; any real state change (glViewport, glColorMask, glDepthMask, glEnable/Disable of DEPTH_TEST/BLEND/CULL_FACE, glLoadIdentity, glScissor values, glDepthFunc, glPolygonMode) sits between the clear and the draw
(no-op calls such as glDisable of an already disabled capability, glActiveTexture, glFlush/glFinish do not heal); the clear is scissored (`glScissor(1,1,62,62)`, which avoids the fast-clear path); the next program is the same dyn program; the next draw is fixed function.
Code read (GLDriver corpus): `gld_clearBuffers` -> `gld_clearStreamBuffers` -> `gld_emitClearFillPacket` + `gld_emitInternalViewportPacket`, which wraps an internal draw in
`gldEnterInternalDrawState` / `gldLeaveInternalDrawState` (part_012.c 3248/3478): Enter forces `ctx+0x23e0 = 0` (fragment program variant selector), Leave restores it, zeroes the current program state's "emitted" words
(`drawStateWords[0]`, `[0x4c0]` or `[7]`, `[0x54b]`) and calls `gldRebindCurrentProgram`. A state change sets `ctx+0x29` and re-validates everything; without one the draw uses the state prepared during the clear. Which per-program word
the ADDRESS/ARL program leaves different is not established.

## #27 root-cause trace (Dec 9) — NOT yet resolved
Diagnostic patch: `Tools/diag/gld_ring_dump_27.patch` (GLD_RING_DUMP=1 env: dumps ring submits, Enter/Leave/PKT860 state, PRIMV). Apply with `git apply`, build with build_gld_image.sh.
Data (dyn_black_probe scenario fail vs control, G5):
- Failing draw (quad) goes through `gldPrimInlineQuads` (0x917/0x308c8 per-vertex attribute regs); control emits 0xc0303500 packets (different path, control draws a plain program first so ring structures are not directly comparable).
- Clear's `gldEnterInternalDrawState` snapshots `ctx+0x248c` (VAP vtx size) and the CONTENTS of the current stream-control words (`*(ctx+0x2440)`, `*(ctx+0x2444)`), `gldLeaveInternalDrawState` restores them. After the dyn-index program Enter sees 248c=0/1ba0=0 (control: 248c=c); Leave restores 0 into ctx+0x248c and 1ba0 stale (3/4 vs 0).
- At the post-clear draw the PKT860 state packet again carries 248c=c, 1ba0=4, 1b9c=3, so the state words are correct at draw time; failing draw still renders black. Remaining unknown: what in the failing draw's packet stream (stream-control re-emit skipped because ctx+0x2440 already == be4 block while hardware holds the clear's stream config?) differs. Unproven.
- Not established: why draw does not re-emit VAP_PROG_STREAM_CNTL after Leave; no fix applied. Hypothesis to test next: Leave restores ctx+0x2440 pointer/contents without re-emitting hardware stream control (gldPrimInline* only re-emit when pointer != own block).

### #27 follow-up (Dec 9, later) — corrections and narrowed facts (still unresolved)
Patch `Tools/diag/gld_ring_dump_27.patch` updated (adds BIND/VALIDATE/UPDDISP/INLINEQ/PKT860 prints). NOTE: run harness env files must point to the new `gld_<HEAD sha>` dir after HEAD changes (two runs used a stale image).
- Scenario is: draw with dyn program P1; glUseProgram(G green); glClear; draw quad with G. Black only when P1 is the dyn (ARL) program.
- Ruled out: stale vap vtx size (`248c` is correct again in the draw's state packet); the FF-VS constants at 0x400 (control also draws after the clear's identity upload and passes); `gld_bindProgramStateAndEmit` is never called in either run.
- Post-clear, `_gldUpdateDispatch`/`gld_validateStreamState` run ONLY in the passing run (after glViewport); the failing draw uses the dispatch table installed before the clear and goes through `gldPrimInlineQuads` (INLINEQ prints; PRIMV never) which emits pre-transformed window-space positions (0.0,64.0,0.5,1.0 via reg 0x308c0). The passing draw emits clip-space (+-1) vertices via 0xc0303500 packets.
- Hypothesis (unproven): the inline/pre-transformed path needs HW VTE/viewport state that the clear's internal draw overwrote (clear uploads its own 0x3fe viewport constants and VTE state; Leave does not restore the user's), or the engine selects the pre-transformed path for P1's program kind and the HW stays in TCL mode (VAP_VTE_CNTL 0x43f in both). Next step: compare VAP_VTE_CNTL/0x3fe constants of the failing inline draw against a passing inline draw (e.g. general() 'varyings' case) using the same ring dump.

### #27 hypothesis test (Dec 9): VTE/viewport-state hypothesis REFUTED
Experiment: `GLD_FORCE_VTE` (in the diagnostic patch) forces the inline quad draw's VAP_VTE_CNTL (reg 0x82c in its own draw header) to 0x405 (the value the clear's pre-transformed fill uses) instead of ctx's 0x43f. Ring confirms the draw (words ~17760) carried 0x405; the pixel stayed 0,0,0 (still black). So a VTE/viewport-scale mismatch on the inline draw is NOT the cause (or not the only one).
Also established from the DB_GENERAL run: in all PASSING sequences (varyings/4-texcoords/branch -> green) the post-clear green draw does NOT go through gldPrimInlineQuads (no INLINEQ line); only the failing sequence does. The failing sequence's last pre-draw `_gldUpdateDispatch` has dirty bits d0=a00200 d1=ffff d2=c0ff00f1 d3=567ffff (near-full revalidation) vs d3=5c00000 in the passing ones. Remaining unknown: why this draw is black (draw may not render at all, FS output black, or clipped) and why only this sequence takes the inline path.

### #27 ROOT CAUSE FOUND AND FIXED (Dec 9) — GLEngine `_gleSwitchToNonRevertRenderer` ordering defect
Chain (all measured on the G5 with the GLD_RING_DUMP patch, Tools/diag/gld_ring_dump_27.patch):
1. The dyn (ARL) program makes the engine switch to the software renderer and back (engine ctx flags 0x7581: 4->0->4, 0x7580 (HW-TCL mode) 1->0).
2. On the switch back, `_gleSwitchToNonRevertRenderer` (part_041.c) calls `_gleUpdatePrimitiveData`/`_gleUpdateDrawArraysFuncs`/`_gleSelectVertexSubmitFunc` BEFORE it stores the new mode flag `ctx+0x7580 = switchFlags & 1` at the function's end. The selectors read the old value (0), so the engine keeps the SOFTWARE vertex path (`_gleVPRenderQuads`, window-space vertices written to the second buffer ctx+0x4864) while 0x7580 becomes 1.
3. The driver (`_gldUpdateDispatch`, result=7) correctly installs `gldPrimInline*` (compact hardware-TCL vertex layout). The engine hands it the software buffer (16-qword vertices, slot0 = window position): the inline function reads it with stride 3 and emits garbage vertices -> black quad. (Measured: engine ctx+0x4854 holds the correct compact vertices, the pointer passed was ctx+0x4864; ring words show vertices (0,64,.5,1)/(-1,-1,0,1)/zeros.)
4. Any later state change (e.g. glViewport) re-runs UpdatePrimitiveData with 0x7580==1, which is why that "healed" it; plain first programs never leave the software renderer so they never hit it.
Fix: store `ctx+0x7580 = switchResult & 1` before the selectors (Userspace/GLEngine/ppc/part_041.c, deliberate deviation from stock ordering).
Verification (G5, rebuilt GLEngine gleng_d88b4ed3 + rebuilt GLDriver): dyn_black DB_SWEEP DB_POST=0 now pixel 0,255,0 (was 0,0,0); DB_GENERAL 'dyn -> green' now 0,255,0; scenario B passes; GL feature suite npotfix = identical summary to npot49 baseline (84 programs, same 2 known non-zero exits).
Earlier hypotheses refuted: stale vtx size, FF-VS constants, VTE/viewport (forcing VTE=0x405 did not help).

## #318 (Dec 9)
Fixed: wrong constant lanes in merged MAD (Inst__mergeSplatSourceInsts_001621c8). q4/q8 now 128,128,32. Evidence: Tests/evidence/dec09_318/EVIDENCE.md. Related unfixed: r7 (ValueKey literal path), filed separately.

## #320 (Dec 9)
Fixed: dropped 4th arg (source lane byte, r6) to IRInst vslot 0x88 in Inst__insertMovForExtraSource_0015f44c and Inst__tryComposeSelectWithProducer_00149de4; r7 now 0,38,77. Evidence: Tests/evidence/dec09_320/EVIDENCE.md.
