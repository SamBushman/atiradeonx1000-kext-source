# head3xx7 (Dec 19 2026, fork G; built, NOT installed, no runs) = head3xx6 + #386/#388/#390 (GLDriver), #391/#392 (GLEngine), #389 (glprog), #387 (VA)

| image | md5 | source (branch tip built) | head3xx6 md5 |
|---|---|---|---|
| gld_ATIRadeonX1000GLDriver | 20782dd9f79c8d4312cc3d0e5a267a35 | head3xx7-gld 78b9ceda (= gld-r383e-zeroinit-exp 2ca5a886 + 3a7b3728 37dd9ec0 ac63c4bf b5fe59a9); G5 ~/rung3/gld_78b9ceda | 1d30c6ac1285b5eb519e320d51bb53b2 |
| gleng_GLEngine | 6a22a35c55f91e4cd1e4fb8a4831b442 | head3xx7-gleng ca8c5050 (= b12a5097 + #391 + #392 + the double-cast fix); ~/rung3/gleng_ca8c5050 | 3e00644a9c24ee17bd2b94c38f72f0c8 |
| libGLProgrammability.dylib (install name; sbs/fuzz form 17b6fbb0583d1ae108e00a0e9f4421c4) | 076704cfcf75f51640eee95f7fe2d8c8 | head3xx7-glprog f7e3be71 (= 97d5170e + 37192bca); ~/rung3/us_f7e3be71 | cc02624b4ffecd211007a251baea073b |
| va_ATIRadeonX1000VADriver | 9765732e375f10ca29ea04a1dac46381 | head3xx7-va 858efb14; ~/rung3/us_858efb14 | 76ef8913c42097a402cbe7a4896743c3 |
| ga_ATIRadeonX1000GA | 82bb02313825fcbdada4cb72bccb5d6c (built, gate equal) | same tree | same |
| libGL.dylib | 6b3df3d64ef030118eefdd23db4f2a9d (built, gate equal) | same tree | same |
Swap set: G5 ~/rung3/swap_head/head3xx7/ (all six files copied from THESE builds, md5 of every file and md5.txt verified against this table: swapverify.txt).
The first GLEngine build 77ffda02 (d7c21d48...) is SUPERSEDED: it contained 4 call-through-void-cast sites compiled to `twnei r3,0` (#391 follow-up, see below). Do not use it.

## Gates
- warn gate ('will abort' / non-compatible / incompatible / implicit declaration counts in the build logs): gld 0/0/0/0, glprog 0/0/0/0 (install + sbs), va/ga/libgl 0/0/0/0, gleng ca8c5050 0 (77ffda02 had 4).
- Trap instructions (tw*) in changed code vs head3xx6: 0 new in all four images (stream-diff hunks). GLEngine 77ffda02 had 2 functions with a new `twnei r3,0` (found by this check).
- nm -u: identical to head3xx6 for gld, gleng, va, glprog (glprog differs only in the file-name header line).
- data_ptr_compare (STOCK vs image, stock .syms; no ledger): output identical to head3xx6's for gld, gleng, va; glprog identical after masking address numbers (text layout shifted 16 bytes). No new data differences.
- image_function_diff (masked otool -tV): gld 22, gleng 5, glprog 5, va 1 functions; the same functions are listed with categories in changed_<corpus>.tsv.
- Stream diff vs head3xx6 (SKIPDATA image_stream_diff via isd_det.py): changed_<corpus>.tsv, one row per changed function, category source-edit | displacement-only | padding-nop | data-symbol-rename | compiler-effect | UNEXPLAINED (0 UNEXPLAINED).

## Counts
gld 39 changed: 16 source-edit, 18 displacement-only, 3 padding-nop, 2 compiler-effect (gld_readbackTextureLevel, IRInst__query68AndWord4fNotMasked). (5 of 21 source-edited GLDriver functions are byte-identical.)
gleng 5 changed: 5 source-edit (_gleMap1ColordLoad, _gleMap1VertexAttrib4dLoad, _gleUbyteFilter3, _gleShortFilter3, _gleByteFilter3); the four caller functions with the cast edit are byte-identical to head3xx6.
glprog 23 changed: 3 source-edit, 19 displacement-only, 1 data-symbol-rename (TGenericLinker::CollectClientAttributeBindings). va 1 changed: 1 source-edit (ava_clear_list_marker).
## compiler-effect explanations
- gld_readbackTextureLevel: PROBE build d8ab4b68 (head3xx6 source + ONLY the part_005 `gldUpdateTextureTargetDirtyMask` return edit, md5 543ac75e37341a37f22a25d4b8bcc6e6) reproduces the identical instruction diff for this function (extra `stw r11,0x94(r1)`, shifted branches, +3 trailing nops) with no edit in the function: a gcc 4.0.1 whole-TU code-generation effect of that hunk in part_005.c. The probe also moves _gldUpdateDispatch/gld_buildHardwareStateBuffer by 0x10 displacement only.
- IRInst__query68AndWord4fNotMasked (part_031.c): register allocation r31->r29 (stmw/lmw) with no edit in the function; part_031.c contains #386/#388 edits: same class. No probe built for this one.
Semantic equality of compiler-effect functions is NOT proven by the diff: they need rerun evidence like source-edited functions (H).
