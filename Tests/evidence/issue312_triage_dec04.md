# Issue #312 (GLEngine spec completeness after #311) - results of Dec 4

Rebuilt GLEngine vs stock. Inputs: stock `GLEngine.bundle.bin` (md5 02f4a285...), rebuilt image `gleng_fix311f` (all rows below) and `gleng_baeb66b2` (after the fix of criterion 3).
Data: `~/g5logs/final_eval/dec02/{live/audit,ctxdiff_clip2,links}`.

## Criterion 3 - other literals / adjacent locals: ONE real defect found and fixed

Method: the LINKED trees (link_corpus.py output = the C that is compiled; the raw corpus still has Ghidra's `DAT_` forms that the link step rewrites) of all six corpora were scanned for hex literals that fall
into the stock image's data range (GLEngine 0x108000-0x140000, GLDriver 0x1d8fe4-0x1f0000, GA 0xca90-, VA 0xd014-, libGL/glprog the dylib's own 0x92f.../0x97b... range), and for literals equal to a function entry.

| corpus | literals in the stock data range, linked tree | verdict |
|---|---|---|
| GLEngine | 4: `0x110328/0x110389` (`_glGetString_Exec`, fixed in #311), **`0x1111d0` x2 (`_gleFillImage`, `_gleEmptyImage`)** | **defect, fixed (baeb66b2)** |
| GLDriver | 2: `dataCacheBlockTouch(0x1d91c8)` (a `dcbt` prefetch hint, cannot fault), `staleArgR5 = 0x1dc04c` (dead register residue; the real use two lines above is a symbol) | benign |
| GA, VA | 0 (other hits are `ctx + offset` field offsets and 0x10000-style packet constants) | clean |
| libGL, libGLProgrammability | 0 | clean |

The defect: `keepMask = *(byte *)(-skipBitsThenBitShift + 0x1111d0)` = the stock's `_LowBitsMask + 8 - shift` (`_LowBitsMask` is at 0x1111c8, `_HighBitsMask` at 0x1111d4; 0x1111d0 is an interior address, so
the link step's exact-symbol rewrite did not match it). In the rebuilt image 0x1111d0 is unrelated memory. The functions are the GL_BITMAP pixel-store paths (`_gleFillImage`: glBitmap / glTexImage /
glDrawPixels recorded in display lists; `_gleEmptyImage`) with a GL_UNPACK/PACK_SKIP_PIXELS that is not a multiple of 8.
Fix: `((byte *)&_LowBitsMask)[8 - skipBitsThenBitShift]` (part_049.c, `extra_decls.h`). Test `Tests/userspace/bitmap_skip_test.c` (glBitmap compiled in a display list, 2 bit orders x 16 skips x 3 widths, plus
glReadPixels GL_BITMAP with the same skips; 128 hashes): stock vs rebuilt `gleng_fix311f` **82 of 128 lines differ**; rebuilt `gleng_baeb66b2` **0 differ**. `issue310_uniformmatrix4_list_test` PASS 0/576 and the
540-scenario `clipvarray_hash_test` still identical to stock on the new image.
Why the GL suite never saw it: no feature program draws a bitmap through a display list with a sub-byte skip.

Adjacent-locals class (#282): `frame_adjacency_audit.py` over all corpora: NEG 0, MEM 28 (GLEngine 5, libGLProgrammability 23) on the RAW corpus; every flagged object is a frame struct in the LINKED tree
(`&(*(unsigned int *)((char *)ghidra_frame + N))`, one struct per function, so the members are adjacent by construction); spot-checked `_glePPParse`, `_gleSwitchRenderersWriteBuffers`, yyparse `yyval`, `_FlattenIf`,
`_IncreaseHashTableSize`, `_AddToAvailableCopyTable`. `local_run_audit.py`: 0 rows in all six corpora.

## Criterion 2 - `_gleExecuteClippedVertexArray` (stock 0xdae98)

Not reachable live (render mode -> TCL path, feedback/select skip `_gleExecuteVertexArray`, the software renderer never calls it: 0 hits under gdb; forcing ctx+0x7580=0 on a hardware context crashes at PC 0 in
stock AND rebuilt). Unicorn differential with a populated array state (`gleng_ctx_diff.py` `GC_CLIPSTATE/GC_IDXFILL/GC_CLIPFLAGS`, `Tools/userspace/emu/clip_matrix.sh`): 10 primitive modes x 4 index types
(0x1401, 0x1403, 0x1405, 0x14ff = malloc'd sequential index array) x 6 clip-code patterns (all inside, mixed, trivially rejected, clippable) x counts 3/6/9 = **720 scenarios**, stock coverage up to 395 distinct
instruction addresses (the default-state run reached 44). Every call through the draw hook (ctx+0x11b9), the clip hook (ctx+0x49c4) and `_gleFlushIndexStack` / `_gleVAClipLine` is recorded in both images.

| verdict | scenarios | meaning |
|---|---|---|
| REORDERED | 545 | identical reads/writes/calls per segment, different order |
| IMAGE_ADDR_DEP | 157 | all index type 0x14ff: the return register differs after `_free` (stock r3 = residue of the void call, rebuilt returns the never-assigned local `r3AfterCall1`); no caller reads it (void API) |
| READ_SET | 18 | mode 8 (QUAD_STRIP) count 3: the stock hoists the two leading index loads (`pc 0xdbcbc/0xdbccc`) above the `count < 4` test, the rebuilt does not read them; the values are dead |

Recorded indirect-call rows whose r3..r9 differ: 4336 raw, **0 after dropping residue** (f-registers and r10: the callees take at most 7 arguments) and stack addresses (frame layout) -
`Tools/userspace/emu/clip_matrix_filter.py`. Limit: synthetic context (vertex data is zero), so this proves the index/clip-code logic and the call contract, not numeric results of the clipping callee (a real function
`_gleVAClipLine` runs on both sides with the same inputs).

## Criterion 1 - the 252 windowed rows (indirect_contract_compare.py)

252 = 140 MEMREG + 94 STACK + 18 COUNT (stock vs `gleng_fix311f`). The GATE form (`--gate 0x4858,0x485c`, the vertex cursor) has 0 rows.
Second filter `--funcwide`: a MEMREG row is kept only when the rebuilt FUNCTION never reads the offset (the per-site pairing mis-pairs reordered sites): 140 -> 90 rows; STACK compared per function as sorted per-site slot counts:
94 -> 55 functions. `Tools/userspace/indirect_row_classify.py` then splits the 90 MEMREG register entries by the contiguity rule (an argument register rK is only plausible when every lower argument register is defined in the window or an
incoming argument): 71 GAP (not an argument), 40 OPEN (hand-read below).

**COUNT (18)**: stock-only sites are (a) jump tables - `rlwinm r9,rX,2,0,29; lwzx; add r0,r0,r2; mtspr ctr,r0; bctr` (`_gleBuildVertexFuncNO` 2 of 3, `_gleSetArrayLoadAddressNO` 0x4e020, `_gleArrayIncAndStoreVertexLoop` 0x4eb9c,
`_glBufferData_Exec_body` 0x58b10, `_glColorTableParameter{fv,iv}_Exec` 0x6164c/0x6186c, `_glGetColorTableParameter{fv,iv}_Exec` 0x61acc..0x61cd8, `_glePPSetFuncNeeds` 0xb4cb0, `_gleTypeSize` 0x104160): the rebuilt compiles the
switch as a compare chain; (b) a computed DIRECT call (`addis r12,r31,0xf; addi r12,r12,0xd41c; mtctr; bctrl` at `_gleCreateFuncCacheElem` 0x1ded4 = `_gleBlockClear(newElem + 8, slotCount)`, same arguments in the corpus, part_002.c:5336).
Rows with stock 0 / rebuilt N (`_glePPUpdateProgram`, `_glFinishObjectAPPLE_Exec`, `_glColor3{d,f,ub}_CompExec`, ...) have more indirect calls in the rebuilt than the stock: no stock-only input can be lost.

**MEMREG OPEN, 9 families, each read against the stock disassembly and the corpus call**
- `glUniform{1..4}{f,i}[v]ARB_Exec`, `glUniformMatrix{2,3,4}fvARB_Exec` (31 rows, `r9<-0x8884`): r9 is the per-renderer record pointer, used only as the base of `lwz r12,0x194(r9)`; the call is `r3 = *(ctx+0x85ac)`, `r4 = *(prog+0x4e4)`,
  `r5 = 2` (stock 0x89764-0x89790 and the same shape in all 19 functions); the corpus passes the same three (part_025.c:1778 `(**(code **)(*rendererCallbacks + 0x194))(*rendererHandlePtr, *(prog+0x4e4), 2)`). r6..r8 are undefined in the window: r9 is not an argument.
- `_gleDrawPixelsFast` (`r9<-0x18`, `r10<-0x8884`): stock 0xcaa90-0xcaab4: `r10` = record base for `lwz r12,0x1c4(r10)`, `r9` = table base for `lwzx r11,r2,r9`; arguments r3,r4=1,r5. Not arguments.
- `_gleBeginPrimitiveTCLFunc`, `_gleBeginPrimitiveTCLRDirtyFunc`, `_gleFlushPrimitiveTCLFunc`, `_gleFlushPrimitiveTCLRDirtyFunc` (`r4<-0x4a10`): `lha r4,0x4a10(r30)` is the 2nd argument of the `ctx+0x46e8` call (stock 0x1d16c); the corpus passes
  `(int)*(short *)(glContext + 0x4a10)` (part_002.c:4752, part_053.c:186, part_009.c:684, part_053.c:126).
- `_gleUpdateFogData`, `_gleSetRasterPos`, `_gleSetWindowPos` (`f1<-...`): stock `lfs f1,K(rX); lwz r12,0x4fe4(r30); bctr`: the f1 argument of the fog function; the corpus makes the typed call
  `(double (*)(int,double))(glContext + 0x4fe4)(glContext, (double)value)` (part_001.c:1768, part_008.c:4163, part_056.c:272/277), so f1 is passed explicitly.
- `_gleExecuteVertexArrayRange` (`f1..f4<-0x3ee4`): stock 0x44f84-0x44fbc sets r8 = `*(ctx+0x4854)`, f1..f4 = the 0.0 constant, forwards r4..r7,r9; the corpus (part_006.c:5498) passes `*(ctx+0x4854)` in the r8 position, `f0` x4 and the forwarded words.

**STACK (94 rows / 55 functions)**: the tool counts every `stw/stfs/stfd rN,0x38..0x7c(r1)` in the window as an outgoing stack argument, but that area is also the compiler's scratch.
- 20 `glColor{3,4}{b,s,i,ui,us}[v]_Exec` (callee = the colour function at `ctx+0x4de0`, arguments r3 + registers): the `0x40/0x44(r1)` stores are the int->double magic-number conversion (`lis r0,0x4330; stw r4,0x44(r1); stw r0,0x40(r1); lfd f11,0x40(r1)`, stock 0x5a47c-0x5a490); not arguments.
- the remaining 35: **real defect class - dropped 9th+ (stack) arguments on indirect plugin calls.** Ghidra decompiled `(**(code **)(ctx+slot))(8 args)` and the corpus never ExtendParams'd indirect calls, so the stack words the stock stores at r1+0x38.. were never passed. Callee arity from GLDriver's dispatch table (`glTexSubImage_impl` 15 params at ctx+0x4710, `glCopyTexSubImage_impl` 11 at 0x470c, `glReadPixels_impl`/`gld_drawPixelsDispatch` 10/9 at 0x46a0/0x46a4); each stock site's stores mapped to variables with `siteargs.py` (register -> prologue move -> corpus variable).
  Live confirmation before the fix: `texsubimage_plugin_test` (glTexSubImage1D/2D with every row length x7 formats, CopyTexSubImage2D, DrawPixels) differs from stock only on COPYSUB2D (the callee read garbage for the unset zoffset/height).
  Fixed (commit 401ab1c7): `_glCopyTexSubImage{1,2,3}D_Exec`, `_glCopyTexImage{1,2}D_Exec`, `_glTexSubImage{1,2,3}D_{Exec,ListExec}`, `_glCompressedTexSubImage{2,3}D_Exec`, `_glDrawPixels_{Exec,ListExec}`, `_gleSwitchRenderersWriteBuffers`/`ReadBuffers`, `_gleTextureImageCopy`/`SubImageCopy`, `_gleModifyPluginTextureLevel`.
  Judged scratch/not arguments (stores are spills of saved pixel-store words, magic-number int->double conversion slots, or belong to a branch into a shared local block rather than the indirect call): `_gleUploadPluginTextureLevel`, `_glGetTexParameterfv_Exec`, `_gleSelectPolygonFunc_body`, `_gleGenerateMipmapData` (site 0xfafb0 is a pixel-filter pointer call; the 0x38..0x40 stores feed `b 0xfb8dc`), `_glReadPixels_Exec` (corpus already passes 9). `_gleVtxLight*` and `_gleTextureImagePut_Slow` sites have no indirect-slot argument stores (float constant spills).
  Verification on image `gleng_fix312b` (401ab1c7): `texsubimage_plugin_test` 17/17 lines identical to stock; `bitmap_skip_test` 128/128 identical; `issue310` PASS 0/576; `clipvarray_hash_test` 540 scenarios identical to stock; GL feature suite (84 programs, G5 `~/rung3/final_eval/gleng_fix312b_gl`) output identical to the previous rebuilt run `gleng_fix311e_gl` (redirect log lines removed); the only non-zero programs are accum, pointsprite and texturelod_range, the same three as before.

Status: criterion 3 DONE (1 defect fixed and verified), criterion 2 DONE to the emulation level, criterion 1: COUNT and MEMREG classified; STACK: 20 colour functions proven scratch, 15 real dropped-argument defects fixed (401ab1c7), the rest classified scratch.
